#include "../include/ByteLevelBPE.h"
#include "../include/TsvVocabStorage.h"

#include <sstream>
#include <iomanip>
#include <unordered_set>

std::vector<std::string> ByteLevelBPE::split(const std::string &dataset) {

    std::vector<std::string> arr;
    std::string current;

    auto flush = [&]() {
        if (!current.empty()) {
            arr.push_back(std::move(current));
        }
        current.clear();
    };

    size_t i = 0;
    while (i < dataset.size()) {

        unsigned char c = dataset[i];

        if (c == '[' || c == '<') {
            char close_char = (c == '[') ? ']' : '>';
            size_t close_point = dataset.find(close_char, i + 1);
            size_t newline_point = dataset.find('\n', i + 1);

            if (close_point != std::string::npos &&
                (newline_point == std::string::npos || close_point < newline_point) &&
                (close_point - i) <= 64) {
                flush();
                arr.push_back(dataset.substr(i, close_point - i + 1));
                i = close_point + 1;
                continue;
            }
        }

        size_t char_len = 1;
        if ((c & 0x80) == 0x00) {
            //0xxxxxxx	(c & 0x80) == 0x00	1 個 Byte 的字元	英文字母 A、數字 1
            char_len = 1;
        } else if ((c & 0xE0) == 0xC0) {
            //110xxxxx	(c & 0xE0) == 0xC0	2 個 Bytes 的字元	拉丁變音符號 é、希臘字母
            char_len = 2;
        } else if ((c & 0xF0) == 0xE0) {
            //1110xxxx	(c & 0xF0) == 0xE0	3 個 Bytes 的字元	繁體中文 你、日文假名
            char_len = 3;
        } else if ((c & 0xF8) == 0xF0) {
            //11110xxx	(c & 0xF8) == 0xF0	4 個 Bytes 的字元	表情符號 😀
            char_len = 4;
        }

        if (i + char_len > dataset.size()) {
            char_len = dataset.size() - i;
        }

        std::string token = dataset.substr(i, char_len);

        if (char_len == 1) {
            if (std::isspace(c)) {
                flush();
            } else if (std::isdigit(c)) {
                if (std::isspace(dataset[i + 1])) {
                    current += token;
                    flush();
                } else {
                    current += token;
                }
            } else if (std::ispunct(c)) {
                if (std::isdigit(dataset[i - 1]) && std::isdigit(dataset[i + 1])) {
                    current += token;
                } else {
                    flush();
                    arr.push_back(token);
                }
            } else {
                current += token;
            }
        } else {
            uint32_t cp = getUnicodeCodePoint(dataset, i, char_len);
            if (!isHanzi(cp)) {
                flush();
                arr.push_back(token);
            } else {
                current += token;
            }
        }

        i += char_len;
    }

    flush();
    return arr;

}

std::unordered_map<std::string, int> ByteLevelBPE::computeWordFreqs(const std::vector<std::string> &words) {

    std::unordered_map<std::string, int> freqs;

    for (const auto &word : words) {
        freqs[word]++;
    }

    return freqs;

}

std::unordered_map<std::string, std::vector<std::string>> ByteLevelBPE::initializeSplits(const std::unordered_map<std::string, int> &freqs) {

    std::unordered_map<std::string, std::vector<std::string>> splits;

    for (const auto &freq : freqs) {

        std::string word = freq.first;

        std::vector<std::string> token;

        bool is_tag = (word.size() > 3) && (
                (word.front() == '[' && word.back() == ']') ||
                        (word.front() == '<' && word.back() == '>'));

        if (is_tag) {
            token.push_back(word);
        } else {

            for (size_t i = 0; i < word.size(); ++i) {
                const char &c = word[i];
                size_t len = utf8CharLen(c);
                if (i + len > word.size()) len = 1;
                if (len == 4) {
                    token.push_back(word.substr(i, len));
                    i += len;
                } else {
                    std::string single_byte(1, c);
                    token.push_back(single_byte);
                }
            }

        }

        splits[word] = std::move(token);

    }

    return splits;

}

std::unordered_map<std::pair<std::string, std::string>, int, PairHash>
        ByteLevelBPE::computePairFreqs(const std::unordered_map<std::string, int> &freqs,
                               const std::unordered_map<std::string, std::vector<std::string>> &splits) {
    std::unordered_map<std::pair<std::string, std::string>, int, PairHash> pair_freqs;

    for (const auto &entry : freqs) {
        const std::string &word = entry.first;
        int word_count = entry.second;

        const auto &tokens = splits.at(word);
        if (tokens.size() < 2) {
            continue;
        }

        for (size_t i =0; i < tokens.size() - 1; ++i) {
            pair_freqs[{tokens[i], tokens[i + 1]}] += word_count;
        }

    }

    return pair_freqs;

}

std::pair<std::string, std::string>
        ByteLevelBPE::findBestPair(const std::unordered_map<std::pair<std::string, std::string>, int, PairHash> &pair_freqs) {

    int max_freq = 0;
    std::pair<std::string, std::string> best_pair;
    for (const auto &pair_freq :pair_freqs) {
        if (max_freq < pair_freq.second) {
            max_freq = pair_freq.second;
            best_pair = pair_freq.first;
        }
    }

    return best_pair;

}

std::string ByteLevelBPE::mergeBestPair(const std::pair<std::string, std::string> &best_pair) {
    return best_pair.first + best_pair.second;
}

void ByteLevelBPE::train(const std::vector<std::string> &dataset) {

    std::vector<std::string> words;

    for (const auto &data : dataset) {
        std::vector<std::string> tmp_list = split(data);
//        for (const auto &str : tmp_list) {
//            std::cout << str << std::endl;
//        }
        words.insert(words.end(), tmp_list.begin(), tmp_list.end());
    }

    std::unordered_map<std::string, int> freqs = computeWordFreqs(words);
    std::unordered_map<std::string, std::vector<std::string>> freqs_split = initializeSplits(freqs);

    std::unordered_set<std::string> vocab_set;

    for (const auto &freq_split : freqs_split) {
        std::vector<std::string> str_lst = freq_split.second;
        for (const auto &str : str_lst) {
            vocab_set.insert(str);
        }
    }

    std::vector<std::string> vocab;
    vocab.insert(vocab.end(), vocab_set.begin(), vocab_set.end());

    size_t size = 1000000;
    int rank = 0;

    std::unordered_map<std::pair<std::string, std::string>, int, PairHash> merge_rank;

    while (vocab.size() < size) {

        std::unordered_map<std::pair<std::string, std::string>, int, PairHash> pair_freqs = computePairFreqs(freqs, freqs_split);

        if (pair_freqs.empty()) {
            break;
        }

        std::pair<std::string, std::string> best_pair = findBestPair(pair_freqs);
        std::string merged_word = mergeBestPair(best_pair);
        merge_rank[best_pair] = rank++;
        vocab.push_back(merged_word);

        for (auto &freq_split : freqs_split) {
            std::vector<std::string> &total_str = freq_split.second;

            if (total_str.size() < 2) {
                continue;
            }

            for (int i = 0; i <  static_cast<int>(total_str.size()) - 1; ++i) {

                std::string tmp_first = total_str[i];
                std::string tmp_second = total_str[i + 1];

                if (tmp_first == best_pair.first && tmp_second == best_pair.second) {
                    total_str[i] = merged_word;
                    total_str.erase(total_str.begin() + i + 1);
                }

            }
        }
    }

    std::unordered_map<std::string, int> token_ids;
    for (int i = 0; i < vocab.size(); ++i) {
        token_ids[vocab[i]] = i;
    }

//    for (const auto &r : merge_rank) {
//        std::pair<std::string, std::string> pair_format = r.first;
//        std::cout << "[" << pair_format.first << " - " << pair_format.second << "] : " << r.second << std::endl;
//    }

//    for (const auto &v : vocab) {
//        std::cout << v << std::endl;
//    }

//    for (const auto &token : token_ids) {
//        std::cout << "[" << token.first << "]:" << token.second << std::endl;
//    }

    TsvVocabStorage storage;

    if (!storage.save(token_ids, "assets/vocab.txt")) {
        std::cerr << "Error: Failed to save vocab file!\n";
    }

    if (!storage.saveMergeRank(merge_rank, "assets/merge.txt")) {
        std::cerr << "Error: Failed to save merge rank file!\n";
    }

    std::cout << std::endl;
    std::cout << "The total size : " << token_ids.size() << std::endl;


}

u_int32_t ByteLevelBPE::getUnicodeCodePoint(const std::string &str, size_t pos, size_t len) {
    const auto * s = reinterpret_cast<const unsigned char*>(str.data() + pos);
    if (len == 3) {
        return ((s[0] & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F);
    } else if (len == 4) {
        return ((s[0] & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F);
    }
    return 0;
}

bool ByteLevelBPE::isHanzi(uint32_t cp) {
    return (cp >= 0x4E00 && cp <= 0x9FFF) ||
           (cp >= 0x3400 && cp <= 0x4DBF) ||
           (cp >= 0x20000 && cp <= 0x2A6DF);
}

size_t ByteLevelBPE::utf8CharLen(unsigned char lead) {
    if (lead < 0x80) return 1;
    if ((lead & 0xE0) == 0xC0) return 2;
    if ((lead & 0xF0) == 0xE0) return 3;
    if ((lead & 0xF8) == 0xF0) return 4;
    return 1;
}
#include <climits>
#include "../include/EmbeddingTable.h"
#include "../include/ByteLevelBPE.h"

std::vector<int> EmbeddingTable::encode(
        const std::string &text,
        const std::unordered_map<std::string, int> &token_ids,
        const std::unordered_map<std::pair<std::string, std::string>, int, PairHash> &merge_rank) {

    std::vector<int> result;
    std::vector<std::string> words = ByteLevelBPE::split(text);

    for (const auto &word : words) {
        std::vector<std::string> pieces;

        bool is_tag = (word.size() > 3) && (
                (word.front() == '[' && word.back() == ']') ||
                (word.front() == '<' && word.back() == '>'));

        if (is_tag) {
            pieces.push_back(word);
        } else {
            for (size_t i = 0; i < word.size(); ) {
                auto uc = static_cast<unsigned char>(word[i]);
                size_t len = ByteLevelBPE::utf8CharLen(uc);
                if (i + len > word.size()) len = 1;

                if (len == 4) {
                    pieces.push_back(word.substr(i, len));
                } else {
                    pieces.emplace_back(std::string(1, word[i]));
                }
                i += len;
            }
        }

        while (pieces.size() >= 2) {
            int best_rank = INT_MAX;
            size_t best_idx = std::string::npos;

            for (size_t i = 0; i + 1 < pieces.size(); ++i) {
                auto found_couple = merge_rank.find({pieces[i], pieces[i + 1]});
                if (found_couple != merge_rank.end() && found_couple->second < best_rank) {
                    best_rank = found_couple->second;
                    best_idx = i;
                }
            }

            if (best_idx == std::string::npos) {
                break;
            }

            pieces[best_idx] = pieces[best_idx] + pieces[best_idx + 1];
            pieces.erase(pieces.begin() + static_cast<std::ptrdiff_t>(best_idx + 1));
        }

        for (const auto &piece : pieces) {
            auto found_text = token_ids.find(piece);
            if (found_text != token_ids.end()) {
                result.push_back(found_text->second);
            }
        }
    }

    return result;
}

std::vector<int> EmbeddingTable::padding(const std::vector<int> &encode_lst) {
    std::vector<int> result(encode_lst.begin(), encode_lst.end());
    result.resize(MAX_PADDING, 0);
    return result;
}
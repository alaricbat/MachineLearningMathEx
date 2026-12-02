#include <algorithm>
#include <bit>
#include <climits>
#include <cstddef>
#include <random>
#include "../include/EmbeddingTable.h"
#include "../include/ByteLevelBPE.h"

EmbeddingTable::EmbeddingTable(size_t vocab_size, size_t emded_dim, int pad_id, unsigned int seed)
: vocab_size_(vocab_size), embed_dim_(emded_dim), pad_id_(pad_id), weights_(vocab_size * emded_dim, 0.0f) {

    std::mt19937 gen(seed);
    std::normal_distribution<float> dist(0.0f, 0.02f);

    for (float &w : weights_) {
        w = dist(gen);
    }

    if (pad_id_ >= 0 && static_cast<size_t>(pad_id_) < vocab_size_) {
        size_t offset = static_cast<size_t>(pad_id_) * embed_dim_;
        for (size_t d = 0; d < embed_dim_; ++d) {
            weights_[offset + d] = 0.0f;
        }
    }

}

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

std::vector<int> EmbeddingTable::padding(const std::vector<int> &encode_lst) const {
    std::vector<int> result(encode_lst.begin(), encode_lst.end());
    result.resize(MAX_PADDING, 0);
    return result;
}

std::vector<int> EmbeddingTable::paddingWithMask(
        const std::vector<int> &encode_lst,
        std::vector<int> &attention_mask) const {

    std::vector<int> result(encode_lst.begin(), encode_lst.end());
    result.resize(MAX_PADDING, pad_id_);

    attention_mask.assign(MAX_PADDING, 0);
    size_t valid_len = std::min<size_t>(encode_lst.size(), MAX_PADDING);
    for (size_t i = 0; i < valid_len; ++i) {
        attention_mask[i] = 1;
    }

    return result;
}

std::vector<float> EmbeddingTable::lookup(const std::vector<int> &token_ids) const {
    std::vector<float> output;
    output.reserve(token_ids.size() * embed_dim_);

    size_t fallback_id = (pad_id_ >= 0 && static_cast<size_t>(pad_id_) < vocab_size_)
                         ? static_cast<size_t>(pad_id_)
                         : 0;

    for (int id : token_ids) {
        size_t safe_id = fallback_id;
        if (id >= 0 && static_cast<size_t>(id) < vocab_size_) {
            safe_id = static_cast<size_t>(id);
        }

        size_t offset = safe_id * embed_dim_;
        output.insert(
                output.end(),
                weights_.begin() + static_cast<std::ptrdiff_t>(offset),
                weights_.begin() + static_cast<std::ptrdiff_t>(offset + embed_dim_));
    }

    return output;
}
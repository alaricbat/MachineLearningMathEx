#include <unordered_map>
#include <vector>
#include "../include/interface/IVocabLookup.h"

class VocabStore : public IVocabLookup {
public:
    VocabStore() = default;

    explicit VocabStore(const std::unordered_map<std::string, int>& token_ids) {
        set_token_ids(token_ids);
    }

    void set_token_ids(const std::unordered_map<std::string, int>& token_ids) {
        token_ids_ = token_ids;
        rebuild_reverse_map();
    }

    const std::unordered_map<std::string, int>& token_ids() const {
        return token_ids_;
    }

    size_t size() const override {
        return token_ids_.size();
    }

    int get_id(const std::string& token) const override {
        auto it = token_ids_.find(token);
        return (it == token_ids_.end()) ? -1 : it->second;
    }

    std::string get_token(int id) const override {
        if (id < 0 || static_cast<size_t>(id) >= id_to_token_.size()) {
            return "";
        }
        return id_to_token_[static_cast<size_t>(id)];
    }

private:
    std::unordered_map<std::string, int> token_ids_;
    std::vector<std::string> id_to_token_;

    void rebuild_reverse_map() {
        int max_id = -1;
        for (const auto& t : token_ids_) {
            int id = t.second;
            if (id > max_id) max_id = id;
        }
        if (max_id < 0) {
            id_to_token_.clear();
            return;
        }
        id_to_token_.assign(static_cast<size_t>(max_id) + 1, "");
        for (const auto& t : token_ids_) {
            std::string token = t.first;
            int id = t.second;
            if (id >= 0) {
                id_to_token_[static_cast<size_t>(id)] = token;
            }
        }
    }
};
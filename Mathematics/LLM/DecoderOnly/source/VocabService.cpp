#pragma once

#include <string>
#include <unordered_map>

#include "VocabStore.cpp"

#include "../include/interface/IVocabStorage.h"

class VocabService {
public:
    explicit VocabService(IVocabStorage& storage) : storage_(storage) {}

    bool save_from_store(const VocabStore& store, const std::string& filepath) const {
        return storage_.save(store.token_ids(), filepath);
    }

    bool load_into_store(VocabStore& store, const std::string& filepath) const {
        std::unordered_map<std::string, int> loaded;
        if (!storage_.load(loaded, filepath)) {
            return false;
        }
        store.set_token_ids(loaded);
        return true;
    }

private:
    IVocabStorage& storage_;
};
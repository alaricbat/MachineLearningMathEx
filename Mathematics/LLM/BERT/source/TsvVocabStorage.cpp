#include <fstream>
#include "../include/TsvVocabStorage.h"
#include "../include/ByteLevelBPE.h"

bool TsvVocabStorage::save(const std::unordered_map<std::string, int> &token_ids, const std::string &filepath) const {
    std::ofstream ofs(filepath, std::ios::binary);
    if (!ofs.is_open()) return false;

    for (const auto& t : token_ids) {
        std::string token = t.first;
        int id = t.second;
        ofs << escape(token) << '\t' << id << '\n';
    }
    return ofs.good();
}

bool
TsvVocabStorage::saveMergeRank(const std::unordered_map<std::pair<std::string, std::string>, int, PairHash> &merge_rank,
                               const std::string &filepath) const {
    std::ofstream ofs(filepath, std::ios::binary);
    if (!ofs.is_open()) return false;

    for (const auto& entry : merge_rank) {
        const std::string& first = entry.first.first;
        const std::string& second = entry.first.second;
        int rank = entry.second;

        ofs << TsvVocabStorage::escape(first) << '\t'
            << TsvVocabStorage::escape(second) << '\t'
            << rank << '\n';
    }
    return ofs.good();
}

bool TsvVocabStorage::load(std::unordered_map<std::string, int> &token_ids, const std::string &filepath) const {
    std::ifstream ifs(filepath, std::ios::binary);
    if (!ifs.is_open()) return false;

    token_ids.clear();
    std::string line;
    while (std::getline(ifs, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        size_t tab_pos = line.rfind('\t');
        if (tab_pos == std::string::npos) continue;

        try {
            std::string esc = line.substr(0, tab_pos);
            int id = std::stoi(line.substr(tab_pos + 1));
            token_ids[unescape(esc)] = id;
        } catch (const std::exception&) {
            continue;
        }
    }
    return true;
}

bool TsvVocabStorage::loadMergeRank(std::unordered_map<std::pair<std::string, std::string>, int, PairHash> &merge_rank,
                                    const std::string &filepath) const {

    std::ifstream ifs(filepath, std::ios::binary);
    if (!ifs.is_open()) return false;

    merge_rank.clear();
    std::string line;
    while (std::getline(ifs, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        // 從右邊找最後一個 '\t' 取出 rank
        size_t last_tab = line.rfind('\t');
        if (last_tab == std::string::npos) continue;

        // 再往左找前一個 '\t' 分出 first 與 second
        size_t second_tab = line.rfind('\t', last_tab - 1);
        if (second_tab == std::string::npos) continue;

        try {
            std::string esc_first = line.substr(0, second_tab);
            std::string esc_second = line.substr(second_tab + 1, last_tab - second_tab - 1);
            int rank = std::stoi(line.substr(last_tab + 1));

            merge_rank[{TsvVocabStorage::unescape(esc_first),
                        TsvVocabStorage::unescape(esc_second)}] = rank;
        } catch (const std::exception&) {
            continue;
        }
    }
    return true;

}

std::string TsvVocabStorage::escape(const std::string &s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else out.push_back(c);
    }
    return out;
}

std::string TsvVocabStorage::unescape(const std::string &s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char next = s[++i];
            if (next == '\\') out.push_back('\\');
            else if (next == 'n') out.push_back('\n');
            else if (next == 'r') out.push_back('\r');
            else if (next == 't') out.push_back('\t');
            else out.push_back(next);
        } else {
            out.push_back(s[i]);
        }
    }
    return out;
}
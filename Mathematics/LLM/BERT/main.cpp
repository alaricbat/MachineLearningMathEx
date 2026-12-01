#include <filesystem>
#include "include/Gutenberg.h"
#include "include/ByteLevelBPE.h"
#include "include/BookDownloader.h"
#include "include/EmbeddingTable.h"
#include "include/TsvVocabStorage.h"

#include "filesystem"

int main() {

    std::vector<std::string> dataset = Gutenberg::getDatasetText();
//    ByteLevelBPE::train(dataset);

    TsvVocabStorage storage;
    std::unordered_map<std::string, int> token_ids;
    storage.load(token_ids, "assets/vocab.txt");

    std::unordered_map<std::pair<std::string, std::string>, int, PairHash> merge_rank;
    storage.loadMergeRank(merge_rank, "assets/merge.txt");

    std::vector<int> ids = EmbeddingTable::encode(
            "October 26 17 73040 8313802560 [NORMAL][PWF]: 機器的驅動系統運作正常。製程所需的扭矩（Torque）與主軸轉速（Rotational Speed）搭配合理，實際消耗功率在額定範圍內（介於 3500 W 到 9000 W 之間）。",
            token_ids,
            merge_rank
            );

    std::vector<int> padding_ids = EmbeddingTable::padding(ids);

    std::cout << "Size: " << padding_ids.size() << std::endl;

    for (int id : padding_ids) {
        std::cout << id << std::endl;
    }


//    std::cout << "當前工作目錄: " << std::filesystem::current_path() << '\n';

//    std::string s = "October 26 17 73040 8313802560 [CURRENT OPERATING]: <speed>: 1192.60000000001 <process temp>: 307.610000000001 <torque>: 42.37999999999972 <tool_wear>: 180 ";
//    std::string t = "October 26 17 73040 8313802560 [NORMAL][PWF]: 機器的驅動系統運作正常。製程所需的扭矩（Torque）與主軸轉速（Rotational Speed）搭配合理，實際消耗功率在額定範圍內（介於 3500 W 到 9000 W 之間）。";
//    std::string z = "October 26 17 73040 8313802560 [NORMAL][HDF]: 機器製程產生的熱量能正常發散。環境溫度與機器內部製程溫度的差值保持在正常區間內（大於 8.6 K），且主軸轉速正常。 ";
//    std::vector<std::string> vocabs = ByteLevelBPE::split(z);

    return 0;
}

#include <filesystem>
#include "include/Gutenberg.h"
#include "include/ByteLevelBPE.h"
#include "include/BookDownloader.h"
#include "include/TsvVocabStorage.h"
#include "include/bert_emb//Dropout.h"
#include "include/bert_emb/LayerNorm.h"
#include "include/bert_emb/EmbeddingTable.h"
#include "include/bert_emb/PositionalEncoding.h"
#include "include/bert_emb/TokenTypeEmbedding.h"

#include "filesystem"

int main() {

    std::vector<std::string> dataset = Gutenberg::getDatasetText();
//    ByteLevelBPE::train(dataset);

    TsvVocabStorage storage;
    std::unordered_map<std::string, int> token_ids;
    storage.load(token_ids, "assets/vocab.txt");

    std::unordered_map<std::pair<std::string, std::string>, int, PairHash> merge_rank;
    storage.loadMergeRank(merge_rank, "assets/merge.txt");

    EmbeddingTable emb_table(10246, 384, 0, 42);

    std::vector<int> ids = emb_table.encode(
            "October 26 17 73040 8313802560 [NORMAL][PWF]: 機器的驅動系統運作正常。製程所需的扭矩（Torque）與主軸轉速（Rotational Speed）搭配合理，實際消耗功率在額定範圍內（介於 3500 W 到 9000 W 之間）。",
            token_ids,
            merge_rank
            );

    std::vector<int> attention_mask;
    std::vector<int> aligned_ids = emb_table.paddingWithMask(ids, attention_mask);

    std::vector<float> token_embeddings = emb_table.lookup(aligned_ids);
//    for (float t : token_embeddings) {
//        std::cout << t << std::endl;
//    }

    LayerNorm norm(384, 0.5, 0.5, 1e-5);
    std::vector<float> norm_result = norm.forward(token_embeddings, aligned_ids.size());
//    for (const auto &n : norm_result) {
//        std::cout << n << std::endl;
//    }

    Dropout dropout(0.1f, 42);
    dropout.forward(norm_result, true);

    PositionalEncoding encoding(128, 384);
    std::vector<float> encode_result = encoding.build();
//    for (const auto &encode : encode_result) {
//        std::cout << encode << std::endl;
//    }

    TokenTypeEmbedding token_type;
    std::vector<float> type_result = token_type.forward(ids);
//    for (const auto &type : type_result) {
//        std::cout << type << std::endl;
//    }

//    std::cout << "當前工作目錄: " << std::filesystem::current_path() << '\n';

//    std::string s = "October 26 17 73040 8313802560 [CURRENT OPERATING]: <speed>: 1192.60000000001 <process temp>: 307.610000000001 <torque>: 42.37999999999972 <tool_wear>: 180 ";
//    std::string t = "October 26 17 73040 8313802560 [NORMAL][PWF]: 機器的驅動系統運作正常。製程所需的扭矩（Torque）與主軸轉速（Rotational Speed）搭配合理，實際消耗功率在額定範圍內（介於 3500 W 到 9000 W 之間）。";
//    std::string z = "October 26 17 73040 8313802560 [NORMAL][HDF]: 機器製程產生的熱量能正常發散。環境溫度與機器內部製程溫度的差值保持在正常區間內（大於 8.6 K），且主軸轉速正常。 ";
//    std::vector<std::string> vocabs = ByteLevelBPE::split(z);

    return 0;
}

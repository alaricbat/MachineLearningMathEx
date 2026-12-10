#include <filesystem>
#include "include/Gutenberg.h"
#include "include/ByteLevelBPE.h"
#include "include/BookDownloader.h"
#include "include/TsvVocabStorage.h"
#include "include/bert_layer/Linear.h"
#include "include/bert_emb/BertEmbedding.h"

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
    std::vector<int> token_type_ids(aligned_ids.size(), 0);

    BertEmbedding bert_emb;
    std::vector<float> bert_emb_result = bert_emb.forward(aligned_ids, token_type_ids, true);

    Linear linear(384, 555, true, 42);
    std::vector<float> linear_result = linear.forward(bert_emb_result).data;

    std::cout << "[The final size]: " << linear_result.size() << std::endl;

    return 0;
}

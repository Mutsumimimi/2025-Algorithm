#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <numeric>

long long func(int N, const std::vector<int>& arr) {
    // 统计每个编号的出现频率
    std::map<int, long long> counts;
    for (int id : arr) {
        counts[id]++;
    }

    long long partA = 0; 
    long long partB = 0;           
    // 遍历所有出现过的编号
    for (const auto& pair : counts) {
        long long count = pair.second;
        
        if (count > 2) {
            partA += (count - 2);
        } else if (count == 1) {
            // 这部分人是单人 (B1)
            partB += 1;
        }
    }
    
    // a. partA 个人必须调整
    // b. 这 partA 个人优先配对 partB 个人
    // 剩下的单人 (remaining_singles) 需要互相配对，每两人只需要 1 次调整
    long long remaining_singles = 0;
    
    if (partA >= partB) {
        // 多余人数足够配对所有单人，且还有剩余
        // 所有 partB 个人都被多余的人配对
        // 总调整人数就是必须调整的 partA
        remaining_singles = 0;
    } else {
        // 多余人数不足以配对所有单人
        remaining_singles = partB - partA;
    }

    long long total = partA + (remaining_singles / 2);

    return total;
}

int main() {

    int N;
    std::cin >> N;

    std::vector<int> arr(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> arr[i];
    }

    long long result = func(N, arr);
    
    std::cout << result << "\n";

    return 0;
}
#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <numeric>

long long func(int N, const std::vector<int>& arr) {
    std::map<int, long long> counts;
    for (int id : arr) {
        counts[id]++;
    }

    // Sum( max(0, count_i - 2) )
    long long total = 0;
    int single = 0;
    for (const auto& pair : counts) {
        long long count = pair.second;
        
        // 如果出现次数大于 2，则多余的人需要调整。
        if (count > 2) {
            total += (count - 2);
        }
        // 如果 count <= 2 (0, 1, 2)，加上count = 1时的元素的一半
        else if(count == 1) {
            total += single;
            single = 1 - single;
        }
    }

    return total;
}

int main() {
    // 示例输入：
    int N;
    // 假设从标准输入读取 N
    if (!(std::cin >> N)) return 0;

    std::vector<int> arr(N);
    for (int i = 0; i < N; ++i) {
        if (!(std::cin >> arr[i])) return 0;
    }

    long long result = func(N, arr);
    
    std::cout << result << std::endl;

    return 0;
}
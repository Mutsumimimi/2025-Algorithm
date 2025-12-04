#include <iostream>
#include <vector>

/**
 * @brief 使用卡登算法
 */
int64_t use(const std::vector<int64_t>& arr) {
    int64_t current_max = arr[0];
    int64_t global_max = arr[0];

    // 从第二个元素开始遍历
    for (size_t i = 1; i < arr.size(); ++i) {
        // 决定是延续前面的子数组，还是从当前元素重新开始
        current_max = std::max((int64_t)arr[i], current_max + arr[i]);
        
        // 更新全局最大值
        global_max = std::max(global_max, current_max);
    }

    return global_max;
}

int main() {
    int64_t n;
    std::cin >> n;
    std::vector<int64_t> a(n);
    for(int i = 0; i < n; i++) {
        std::cin >> a[i];
    }
    int64_t result = use(a);
    std::cout << result;
    return 0;
}
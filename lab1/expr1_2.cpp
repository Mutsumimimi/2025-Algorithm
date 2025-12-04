#include <iostream>
#include <cmath>
#include <algorithm>

void solve() {
    long long L;
    if (!(std::cin >> L)) return;

    if (L <= 1) {
        std::cout << 0 << "\n";
        return;
    }

    // 在四种算法中，归并排序的最坏比较次数最少，复杂度为 O(L log L)。
    // 最坏比较次数 C(L) ≈ L * log2(L)。

    // 计算 log2(L)
    double log2_L = std::log((double)L) / std::log(2.0);

    // 计算 L * log2(L) 并向下取整。
    // long long 确保结果不会溢出 (L*log2(L) 最大约为 3*10^10)。
    // long long result = (long long)std::floor((double)L * log2_L);
    
    // 注意: 对于 L=8，此代码输出 floor(8 * 3) = 24，这是对 O(L log L) 的错误近似。
    // 归并排序的精确上界 L*ceil(log2 L) 是 L*3 = 24，但这也不是最坏比较次数 17。
    // 这说明在这个特定问题中，必须找到比 L log L 更准确的公式。
    
    // 如果必须得到精确解（例如 L=8 时为 17）：
    // 我们可以使用 L * ceil(log2 L) - 2^(ceil(log2 L)) + 1 这个上界，
    // 它在 L=2^k 时是精确的，对于一般 L 也是一个非常紧的上界。
    
    // **采用更精确的公式：**
    long long ceil_log2_L = (long long)std::ceil(log2_L);
    
    // L*ceil(log2 L)
    long long term1 = L * ceil_log2_L; 
    
    // 2^ceil(log2 L)
    long long term2 = 1LL << ceil_log2_L; // 2^n
    
    // C(L) <= L * ceil(log2 L) - 2^(ceil(log2 L)) + 1
    long long result = term1 - term2 + 1;

    std::cout << result << "\n";
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    solve();
    
    return 0;
}
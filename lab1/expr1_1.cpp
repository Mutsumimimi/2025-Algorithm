#include <iostream>
#include <vector>
#include <numeric>   
#include <algorithm> 
#include <cmath>     

#define TYPE long

int main() {
    TYPE N;
    std::cin >> N;

    // 处理 N=1 或 N=2 的情况
    if (N == 1 || N == 2) {
        std::cout << -1 << std::endl;
        return 0;
    }

    // 读取 N 个魔药量
    std::vector<TYPE> a(N);
    TYPE S = 0; // 初始总和

    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
        S += a[i]; 
    }

    // 排序
    std::sort(a.begin(), a.end());

    // 计算 K (1-based index)
    // K 是严格多于一半，即 floor(N/2) + 1
    TYPE K_val = (N / 2) + 1;

    // 获取第 K 个元素 (0-based index)
    // v 是第 K 个瓶子的魔药量
    TYPE v = a[K_val - 1];

    // 计算 R = 2*N*v - S
    // 需要 x > R
    TYPE R = (2 * N * v) - S;

    // 计算 x = max(0, R + 1)
    // 最小的整数 x > R 是 R + 1
    // 同时 x 必须 >= 0
    // 使用 0LL 来确保 max 函数比较的是 long long 类型
    TYPE ans = std::max(0L, R + 1);

    std::cout << ans << std::endl;

    return 0;
}
#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <numeric>
#include <cmath>

using namespace std;

// 使用 long long 应对 10^9 的成本
typedef long long ll;

void solve() {
    // 1. 读取输入 N 和 K
    int N, K;
    if (!(cin >> N >> K)) return;

    // a_i: 居民 i 当前从事的行业 (1 <= a_i <= K)
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        if (!(cin >> a[i])) return;
    }

    // b_i: 居民 i 的转换时间成本 (1 <= b_i <= 10^9)
    vector<ll> b(N);
    for (int i = 0; i < N; ++i) {
        if (!(cin >> b[i])) return;
    }

    // 2. 分组并收集成本
    // map<行业编号, vector<转换成本>>
    map<int, vector<ll>> industry_costs;
    // 统计初始已覆盖的行业，并找出缺失的行业数量
    vector<bool> covered(K + 1, false);
    
    for (int i = 0; i < N; ++i) {
        industry_costs[a[i]].push_back(b[i]);
        covered[a[i]] = true;
    }

    // 3. 识别缺失的行业数量 m
    int missing_count = 0;
    for (int i = 1; i <= K; ++i) {
        if (!covered[i]) {
            missing_count++;
        }
    }
    
    // 如果没有缺失行业，则成本为 0
    if (missing_count == 0) {
        cout << 0 << "\n";
        return;
    }

    // 4. 确定可转换资源列表 (CostList)
    vector<ll> cost_list;
    
    for (int i = 1; i <= K; ++i) {
        // 只考虑初始有人的行业
        if (covered[i]) {
            vector<ll>& current_costs = industry_costs[i];
            
            // 排序：为了确定哪些是成本最低的 (可转换) 和成本最高的 (保留)
            sort(current_costs.begin(), current_costs.end());
            
            // 必须保留至少 1 名从业者。为了最小化总成本，
            // 我们T假设保留成本最高的那个（current_costs.back()）。
            // 剩下的 c_i - 1 个人都可以被视为可转换资源。
            
            // 将 c_i - 1 个最低的转换成本加入到总列表
            // current_costs[0] 到 current_costs[c_i - 2]
            
            // c_i = current_costs.size()
            for (size_t j = 0; j < current_costs.size() - 1; ++j) {
                cost_list.push_back(current_costs[j]);
            }
        }
    }

    // 5. 最终选择
    // 我们T需要从 cost_list 中选出最小的 missing_count 个成本。
    // 如果 cost_list 的大小小于 missing_count，说明初始已覆盖的行业人数不够，
    // 导致无法填补所有缺失行业。但题目保证 1 <= K <= N，因此 cost_list 的大小应该足够。
    // 最坏情况：N=K，所有 c_i=1，cost_list.size() = 0，但 missing_count=0。
    // 如果 N > K，比如 N=4, K=2, a={1,1,1,1}, b={1,2,3,4}，missing_count=1。
    // cost_list = {1, 2} (3人可转换，保留成本最高的4)。
    // 选最小的 1 个：1。成本=1。
    
    // 对总候选列表进行排序
    sort(cost_list.begin(), cost_list.end());
    
    // 选取最小的 missing_count 个成本
    ll min_total_cost = 0;
    for (long long i = 0; i < missing_count; ++i) {
        // 理论上 cost_list 应该有足够的元素，因为 N 足够大 (N >= K)。
        // 只需要确保我们T不会访问越界，虽然基于约束不会发生。
        if (i < cost_list.size()) {
            min_total_cost += cost_list[i];
        } else {
            // 这种情况不应该发生，但作为防御性编程，我们T可以返回一个错误或根据题意处理
            // 在 N >= K 的约束下，说明 cost_list 里的总人数 >= K - covered_count, 
            // 也就是说总可转换人数 >= missing_count。
            // 但如果 N=4, K=3, a={1,1,1,1}, b={1,2,3,4}。missing=2, cost_list={1,2,3}。
            // 选 2 个：1+2=3。
            break; 
        }
    }

    // 6. 输出结果
    cout << min_total_cost << "\n";
}

int main() {
    // 加快输入输出速度
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();

    return 0;
}
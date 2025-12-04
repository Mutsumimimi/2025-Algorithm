#include <iostream>
#include <vector>
#include <cmath>
#include <cstdint>
using namespace std;

bool is_power_of_two(uint32_t n){
    return n > 0 && (n & (n - 1)) == 0;
}

void result(bool res) {
    if(res == true)
        cout << "Yes";
    else
        cout << "No";
}

int main(){

    int32_t N;
    cin >> N;
    vector<int32_t> arr(N); // 存放第二排输入
    int32_t h = log2(N+1);  // 层高
    // cout << h << endl;
    for (int i = 0; i < N; ++i) {
        if (!(cin >> arr[i])) return 0;
    }

    if(!is_power_of_two(N+1)) {
        result(false);
        return 0;   //如果不是2的幂，结束
    }

    for (int i = 0; i < h; ++i) {
        int32_t elem_num = 1 << i;
        // cout << elem_num << '\n';   // debug
        // compare elem_num elements
        // from arr[elem_num-1] to [2*(elem_num-1)]
        // use stack?
        // push elem_num / 2 and pop the next
        // or directly
        int32_t head = elem_num - 1;
        int32_t tail = 2*head;
        // arr[head + i] == arr[tail - i]
        // for i to elem_num/2

        for (int j = 0; j < (elem_num/2); j++) {
            if(arr[head + j] != arr[tail - j]) {
                result(false);
                return 0;
            }
        }
    }
    result(true);
    return 0;
}
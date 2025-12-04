#include <iostream>
#define DATA (1000000000+7)
// #define DATA (10+7)

int32_t fib(int32_t N){
    // 返回 f(n)
    // N in [60, 2^31-1]

    // 前两项
    int32_t a = 1;
    int32_t b = 1;
    for (int32_t i = 2; i < N; ++i) {
        // 从第三项开始算
        int32_t c = a;
        if (a >> 28) {
            a = (a + b) % DATA;
        } else {
            a = a + b;
        }
        b = c;
    }
    return a;
}

void multiply_mat(int32_t A[][2], int32_t B[][2], int32_t C[][2]) {
    int64_t result[2][2] = {0};
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int t = 0; t < 2; ++t){
                result[i][j] = (result[i][j] + (int64_t)A[i][t] * B[t][j]) % DATA;
            }
            // if (result[i][j] < 0) result[i][j] += DATA;
        }
    }
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            C[i][j] = (int32_t)result[i][j];
        }
    }
}

void fast_pow(int32_t N, int32_t A[][2]){
    // 求矩阵 A = (1, 1; 1, 0) 的N次幂
    int32_t new_mat[2][2] = {{0, 0}, {0, 0}};
    if (N == 1) {
        return;
    } else {
        int32_t halfn = (unsigned(N)) >> 1;
        // 递归
        fast_pow(halfn, A);

        if (N & 1) {
            // odd
            // A = origin * A^2
            int32_t origin[2][2] = {{1, 1}, {1, 0}};
            multiply_mat(A, A, new_mat);
            multiply_mat(origin, new_mat, new_mat);
        } else {
            // A = A^2;
            multiply_mat(A, A, new_mat);
        }

        // new_mat再复制到A
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                A[i][j] = new_mat[i][j];
            }
        }
    }
}



int main(){
    int32_t N;
    std::cin >> N;
    // std::cout << fib(N);

    int32_t A[2][2] = {{1, 1}, {1, 0}};
    // initial
    
    if(N <= 2) {
        std::cout << '1';
        return 0;
    }

    fast_pow(N-1, A);   // 求 A 的 n-1 次幂

    // int32_t result = (A[0][0] + A[0][1]) % DATA;
    std::cout << A[0][0];
    return 0;
}
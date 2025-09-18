
#include <bits/stdc++.h>
using namespace std;

const long long Mod = 1e9 + 7;

long long a[2] = {0, 1};
long long base[2][2] = {{0, 1}, {1, 1}};

void mul1() {
    long long c[2] = {0, 0};
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            c[i] = (c[i] + 1LL * a[j] * base[j][i] % Mod) % Mod;
        }
    }
    memcpy(a, c, sizeof(c));
}

void mul2() {
    long long d[2][2] = {{0, 0}, {0, 0}};
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                d[i][j] = (d[i][j] + 1LL * base[i][k] * base[k][j] % Mod) % Mod;
            }
        }
    }
    memcpy(base, d, sizeof(d));
}

int fibonacci(long long n) {
    // 请完成这个函数，并将答案作为返回值
    while (n) {
        if (n & 1) mul1();
        mul2();
        n >>= 1;
    }
    return a[0];
}

int main() {
    int n;
    cin >> n;
    cout << fibonacci(n) << endl;
    return 0;
}
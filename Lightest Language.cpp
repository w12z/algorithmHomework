#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

long long LightestLanguage(int n, int k, const vector<int> &w) {
    
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }
    cout << LightestLanguage(n, k, w) << endl;
}
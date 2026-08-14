#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <numeric>

using namespace std;

// 计算 GCD
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// 计算 Grundy 数
vector<int> compute_sg(int max_pile) {
    vector<int> sg(max_pile + 1, 0); // 存储每个堆的 Grundy 数
    for (int x = 1; x <= max_pile; ++x) {
        set<int> reachable_states;
        for (int y = 1; y <= x; ++y) {
            if (gcd(x, y) == 1) {
                reachable_states.insert(sg[x - y]);
            }
        }
        // 寻找最小的非负整数不在 reachable_states 中的值
        int mex = 0;
        while (reachable_states.find(mex) != reachable_states.end()) {
            ++mex;
        }
        sg[x] = mex;
    }
    return sg;
}

// 判断游戏赢家
string determine_winner(const vector<int>& piles, const vector<int>& sg) {
    int nim_sum = 0;
    for (int pile : piles) {
        nim_sum ^= sg[pile];
    }
    return nim_sum != 0 ? "Alice" : "Bob";
}
void work() {
	int n; // 棋子堆的数量
    cin >> n;
    vector<int> piles(n);
    int max_pile = 0;
    for (int i = 0; i < n; ++i) {
        cin >> piles[i];
        max_pile = max(max_pile, piles[i]);
    }

    // 计算每个堆的 Grundy 数
    vector<int> sg = compute_sg(max_pile);

    // 输出游戏赢家
    cout << determine_winner(piles, sg) << endl;

} 
int main() {
    int T=read();while(T--) work();
    return 0;
}


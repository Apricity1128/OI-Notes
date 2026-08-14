#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool can_form_decks(int d, const vector<int>& a, int k) {
    int total_needed = 0;
    for (int count : a) {
        if (d > count) {
            total_needed += (d - count); // 这类型需要多少额外卡片
        }
    }
    return total_needed <= k; // 检查所需的卡片是否不超过 k
}

int max_deck_size(const vector<int>& a, int k) {
    int low = 1, high = accumulate(a.begin(), a.end(), 0) + k; // d 的可能范围
    int best_d = 0;

    while (low <= high) {
        int mid = (low + high) / 2;
        if (can_form_decks(mid, a, k)) {
            best_d = mid; // 找到有效的 d
            low = mid + 1; // 尝试更大的 d
        } else {
            high = mid - 1; // mid 太大了，尝试更小的 d
        }
    }

    return best_d;
}

int main() {
    int n, k;
    cout << "请输入卡片种类数 n 和最多购买的卡片数 k: ";
    cin >> n >> k;

    vector<int> a(n);
    cout << "请输入每种卡片的数量: ";
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int result = max_deck_size(a, k);
    cout << "可以创建的最大牌组大小 d 是: " << result << endl;

    return 0;
}


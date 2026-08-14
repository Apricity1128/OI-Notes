#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

int n, m, q;
std::vector<int> s[500005];
std::vector<std::pair<int, int>> t[500005];
int L, R, mx[2000005], tag[2000005];
bool ans[500005];

inline void pushup(int cur) {
	mx[cur] = std::max(mx[cur * 2], mx[cur * 2 + 1]);
}

inline void pushdown(int cur) {
	if (tag[cur] == INT_MAX)
		return;
	if (mx[cur * 2] > tag[cur]) {
		mx[cur * 2] = std::min(mx[cur * 2], tag[cur]);
		tag[cur * 2] = std::min(tag[cur * 2], tag[cur]);
	}
	if (mx[cur * 2 + 1] > tag[cur]) {
		mx[cur * 2 + 1] = std::min(mx[cur * 2 + 1], tag[cur]);
		tag[cur * 2 + 1] = std::min(tag[cur * 2 + 1], tag[cur]);
	}
	tag[cur] = INT_MAX;
}

int main() {
	freopen( "hard.in" , "r" , stdin );
	freopen( "hard.out" , "w" , stdout );
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m >> q;
	std::fill(mx + 1, mx + n * 4 + 1, INT_MAX);
	std::fill(tag + 1, tag + n * 4 + 1, INT_MAX);
	auto update = [&](int cur, int l, int r, auto&& self) -> void {
		if (L <= l && r <= R) {
			if (mx[cur] > R)
				mx[cur] = tag[cur] = R;
			return;
		}
		pushdown(cur);
		int mid = (l + r) / 2;
		if (L <= mid)
			self(cur * 2, l, mid, self);
		if (R > mid)
			self(cur * 2 + 1, mid + 1, r, self);
		pushup(cur);
	};
	auto query = [&](int cur, int l, int r, auto&& self) -> int {
		if (L <= l && r <= R)
			return mx[cur];
		pushdown(cur);
		int mid = (l + r) / 2;
		return std::max(L <= mid ? self(cur * 2, l, mid, self) : INT_MIN,
						R > mid ? self(cur * 2 + 1, mid + 1, r, self) : INT_MIN);
	};
	for (int i = 1; i <= m; i++) {
		int l, r;
		std::cin >> l >> r;
		s[l].push_back(r);
	}
	for (int i = 1; i <= q; i++) {
		int l, r;
		std::cin >> l >> r;
		t[l].emplace_back(r, i);
	}
	for (int i = n; i >= 1; i--) {
		for (const auto& j : s[i])
			L = i, R = j, update(1, 1, n, update);
		for (const auto& j : t[i])
			L = i, R = j.first, ans[j.second] = query(1, 1, n, query) <= R;
	}
	for (int i = 1; i <= q; i++)
		std::cout << (ans[i] ? "YES" : "NO") << '\n';
	return 0;
}

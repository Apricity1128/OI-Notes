#include "testlib.h" 
#include <bits/stdc++.h> 
using namespace std;

int main(int argc, char* argv[]) {
	registerTestlibCmd(argc, argv);
	
	int N = inf.readInt();
	
	std::vector<std::vector<int> > A(N + 1);
	for (int i = 1; i <= N; ++i)
		A[i].resize(N + 1);
	
	for (int i = 2; i <= N; ++i) {
		std::string str = inf.readToken();
		for (int j = 1; j < i; ++j)
			A[i][j] = A[j][i] = str[j - 1] == 'R';
	}

	std::vector<bool> V(N + 1);	
	int maxlen = 0, maxid = 0;
	for (int i = 1; i <= N; ++i) {
		fill(V.begin(), V.end(), false);
		int len = ouf.readInt(N, 2 * N, format("M[%d]", i).c_str());
		int lst = ouf.readInt(1, N, format("route[%d][1]", i).c_str());
		if (lst != i)
			quitf(_wa, format("route[%d] doesn't start with %d", i, i).c_str());
		int lstcol = -1, cnt = 0;
		V[lst] = true;
		for (int j = 2; j <= len; ++j) {
			int now = ouf.readInt(1, N, format("route[%d][%d]", i, j).c_str()); 
			V[now] = true;
			if (lst == now)
				quitf(_wa, format("route[%d][%d] = route[%d][%d]", i, j - 1, i, j).c_str());
			int nowcol = A[lst][now];
			if (lstcol != -1 && lstcol != nowcol) ++cnt;
			lst = now, lstcol = nowcol;
		}
		for (int j = 1; j <= N; ++j) {
			if (!V[j])
				quitf(_wa, format("route[%d] doesn't pass vertex %d", i, j).c_str());
		}
		if (cnt > 1)
			quitf(_wa, format("route[%d] uses more than one ticket", i).c_str());
		if (maxlen < len)
			maxlen = len,
			maxid = i;
	}
	
	if (maxlen == N)
		quitf(_ok, "Excellent routes.");
	else {
		int num = 8 + (8 * (2 * N - maxlen)) / (N - 1);
		double ret = num * 4;
		quitp(ret, format("Score = %d/25, the %d-%s route has K = %d", num, maxid, englishEnding(maxid).c_str(), maxlen).c_str());
	}
	
	return 0;
}

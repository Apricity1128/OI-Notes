#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<string>
#include<cmath>
using namespace std;

int read(){
	char c = getchar(); int f = 1, a = 0;
	while(c != '-' && (c > '9' || c < '0'))
		c = getchar();
	if(c == '-')
		f = -1, c = getchar();
	while(c >= '0' && c <= '9')
		a = a * 10 + (c - '0'), c = getchar();
	return f * a;
}
const int N = 2000010;
int a[N], a2[N];
//int ver[N * 2], head[N], nxt[N * 2], tot = 0;
//inline void add(int x, int y){
//	ver[++tot] = y;
//	nxt[tot] = head[x];
//	head[x] = tot;
//}
int hz[N], qz[N];
int main(){
	freopen("sequence.in", "r", stdin);
	freopen("sequence.out", "w", stdout);
	int n = read();
	for(int i = 1; i <= n; i++){
		a[i] = read() - i;
		a2[i] = a[i] + i + i;
	} memset(hz, -0x3f, sizeof(hz));
	memset(qz, -0x3f, sizeof(qz));
	hz[n] = a[n]; qz[1] = a2[1];
	for(int i = n - 1; i >= 1; i--){
		hz[i] = max(a[i], hz[i + 1]);
	} for(int i = 2; i <= n; i++){
		qz[i] = max(qz[i - 1], a2[i]);
	}
	int ans = 0;
//	for(int i = 1; i <= n; i++){
//		cout << a2[i] << ' ' << qz[i] << '\n';
//	}
	for(int i = 1; i <= n; i++){
		ans = max(ans, hz[i] - a[i] - 1);
		ans = max(ans, qz[i] - a2[i] - 1);
	} cout << ans;
	return 0;
}
/*
6
5 2 4 2 8 8
*/ 

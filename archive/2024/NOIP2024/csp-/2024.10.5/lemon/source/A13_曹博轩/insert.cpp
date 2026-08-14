#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<string>
#include<vector>
#include<cmath>
using namespace std;

long long read(){
	char c = getchar(); long long f = 1, a = 0;
	while(c != '-' && (c > '9' || c < '0'))
		c = getchar();
	if(c == '-')
		f = -1, c = getchar();
	while(c >= '0' && c <= '9')
		a = a * 10 + (c - '0'), c = getchar();
	return f * a;
}
const long long N = 10000010;
//long long ver[N * 2], head[N], nxt[N * 2], tot = 0;
//inline void add(long long x, long long y){
//	ver[++tot] = y;
//	nxt[tot] = head[x];
//	head[x] = tot;
//}
long long a[N], b[N], c[N];
long long qz1[N], qz2[N];
long long q[N + 10010], h = 1, t = 0;
int main(){
	freopen("insert.in", "r", stdin);
	freopen("insert.out", "w", stdout);
	long long n = read(), m = read(), A = read();
	for(long long i = 1; i <= n; i++){
		a[i] = read();
	} long long sum = 0;
	for(long long i = 1; i <= n; i++){
		while(t >= h && i - q[h] >= m){
			h++;
		} while(t >= h && a[q[t]] <= a[i]){
			t--;
		} q[++t] = i;
		if(i >= m){
			sum += a[q[h]];
			b[i - m + 1] = a[q[h]];
		}
	} h = 1, t = 0;
//	for(long long i = 1; i <= n; i++){
//		cout << b[i] << ' ';
//	} cout << '\n';
	memset(q, 0, sizeof(q)); m--;
	for(long long i = 1; i <= n; i++){
		while(t >= h && i - q[h] >= m){
			h++;
		} while(t >= h && a[q[t]] <= a[i]){
			t--;
		} q[++t] = i;
		if(i >= m){
			c[i - m + 1] = a[q[h]];
		}
	}
//	for(long long i = 1; i <= n; i++){
//		cout << c[i] << ' ';
//	} cout << '\n';
	for(long long i = 1; i <= n - m + 1; i++){
		c[i] = max(c[i], A);
	} m++; for(long long i = 1; i <= n; i++){
		qz2[i] = qz2[i - 1] + c[i];
		qz1[i] = qz1[i - 1] + b[i];
	} long long maxx = 0;
	for(long long i = 0; i <= n; i++){
		maxx = max(maxx, c[i + 1] - qz1[i] + qz1[max(0ll, i - m + 1)] + qz2[i] - qz2[max(0ll, i - m + 1)]);
	} cout << sum + maxx;
	return 0;
}
/*
3 2 50
60 100 70
*/

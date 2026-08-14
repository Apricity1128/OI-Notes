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
const long long N = 300010;
//long long ver[N * 2], head[N], nxt[N * 2], tot = 0;
//inline void add(long long x, long long y){
//	ver[++tot] = y;
//	nxt[tot] = head[x];
//	head[x] = tot;
//}
const long long mod = 1e9 + 7;
struct node{
	long long x, y;
}dat[N], q[N * 50]; long long t = 0;
bool cmp(node a, node b){
	return a.x < b.x;
} const long long ny = 500000004;
int main(){
	freopen("cow.in", "r", stdin);
	freopen("cow.out", "w", stdout);
//	kai ll.
	long long qq = read();
	long long f1 = 1, f2 = 1, f3 = 1;
	for(long long i = 1; i <= qq; i++){
		dat[i].x = read(), dat[i].y = read();
		if(dat[i].x > 100000){
			f2 = 0;
		}
	}
	for(long long i = 1; i <= qq; i++){
			long long ans = 0;
			long long f = 1;
			for(long long j = 1; j <= t; j++){
				if(q[j].x == dat[i].x){
					q[j].y = dat[i].y; f = 0;
					break;
				}
			} if(f){
				q[++t].x = dat[i].x, q[t].y = dat[i].y;
			}
			sort(q + 1, q + 1 + t, cmp);
			for(int j = 1; j <= t; j++){
//				cout << "!!" << q[j].x << ' ' << q[j].y << '\n';
			}
			long long sd = q[1].x, cx = q[1].y; 
			for(long long j = 1; j < t; j++){
				if(q[j + 1].x <= sd + cx){
					cx += q[j + 1].y;
//					cout << "?" << sd << ' ' << cx << '\n';
				} else{
					ans = (ans + (sd * 2 % mod + cx - 1 + mod) % mod * cx % mod * ny % mod) % mod;
					sd = q[j + 1].x, cx = q[j + 1].y;
				}
			} cout << (ans + (sd * 2 % mod + cx - 1 + mod) % mod * cx % mod * ny % mod) % mod << '\n';
		}
	}
	return 0;
}
/*
3
4 3
1 5
1 2

9
1 89
30 7
101 26
1 24
5 1
60 4
5 10
101 0
1 200
*/

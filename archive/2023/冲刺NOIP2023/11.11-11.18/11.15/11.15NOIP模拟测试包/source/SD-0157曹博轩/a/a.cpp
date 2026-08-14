#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<string>
#include<cmath> 
using namespace std;

long long read(){
	char c = getchar(); long long a = 0, f = 1;
	while((c < '0' || c > '9') && c != '-')
		c = getchar();
	if(c == '-')
		f = -1, c = getchar();
	while(c >= '0' && c <= '9'){
		a = a * 10 + (c - '0');
		c = getchar();
	} return f * a;
}
const long long N = 110;
long long a[N], b[N];
int main(){
	freopen("a.in", "r", stdin);
	freopen("a.out", "w", stdout);
	long long n = read(), s = read(), m = read(), k = read();
	for(long long i = 1; i <= n; i++){
		a[i] = read();
	} k = k % ((n - (m - s)) * (m - s));
	for(long long i = 1; i <= k; i++){
		swap(a[s], a[m]);
		long long t = a[1];
		for(long long j = 1; j < n; j++){
			a[j] = a[j + 1];
		} a[n] = t;
	}
	for(long long i = 1; i <= n; i++){
		cout << a[i] << ' ';
	}
//	for(long long kk = 1; kk <= k; kk++){
//		for(long long i = 1; i <= n; i++){
//			b[i] = a[i];
//		} for(long long i = 1; i <= kk; i++){
//			swap(b[s], b[m]);
//			long long t = b[1];
//			for(long long j = 1; j < n; j++){
//				b[j] = b[j + 1];
//			} b[n] = t;
//		}
//		cout << kk << ": ";
//		for(long long i = 1; i <= n; i++){
//			cout << b[i] << ' ';
//		} cout << '\n';
//	}
	return 0;
}
/*
10 3 6 30
1 2 3 4 5 6 7 8 9 10
*/

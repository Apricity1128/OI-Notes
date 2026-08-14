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
//void print(__int128 x){
//	if(x < 0){
//		cout << '-';
//		x = -x;
//	}
//	if(x / 10) print(x / 10);
//	cout << (int)(x % 10); return ;
//}
long long phi(long long n){
	long long ans = n;
	for(long long i = 2; i * i <= n; i++){
		if(n % i == 0){
			ans = ans / i * (i - 1);
			while(n % i == 0)n = n / i;
		}
	}
	if(n > 1){
		ans = ans / n * (n - 1);
	}
	return ans;
}
long long gcd(long long a, long long b){
	do{
		a %= b;
		b ^= a; a ^= b; b ^= a;
	} while(b);
	return a;
}
long long fast(long long a, long long b, long long c){
	long long ans = 1, base = a % c;
	while(b > 0){
		if(b & 1 != 0){
			ans = (ans * base) % c;
		}
		base = (base * base) % c;
		b >>= 1;
	}
	return ans;
}
int kdl(int a, int b, int m){
	long long pm = phi(m);
//	cout << a << ' ' << b << ' ' << m << ' ';
	if(pm <= b){
//		cout << "!\n";
		return fast(a, b % pm + pm, m);
	}
	else if(gcd(a, m) == 1){
//		cout << "!!\n";
		return fast(a, b % pm, m);
	}
	else{
//		cout << "!!!\n";
		return fast(a, b, m);
	}
}
int main(){
	freopen("b.in", "r", stdin);
	freopen("b.out", "w", stdout);
	long long a = 1, b = 1, c = 0;
	long long x = read(), y = read(), n = read(), m = read();
	for(long long i = 3; i <= n - 1; i++){
		c = a + b;
		a = b, b = c;
	}
//	cout << a << ' ' << b << '\n';
//	cout << kdl(x, a, m) << ' ' << kdl(y, b, m) << '\n';
	cout << (long long)(kdl(x, a, m) * kdl(y, b, m)) % m;
	return 0;
}
/*
7 2 7 10
*/

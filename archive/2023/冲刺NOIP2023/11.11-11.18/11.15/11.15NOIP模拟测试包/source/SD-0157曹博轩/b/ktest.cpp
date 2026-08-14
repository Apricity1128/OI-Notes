#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<string>
#include<cmath>
using namespace std;

long long read()
{
	char c = getchar();
	long long f = 1;
	long long a = 0;
	while(c != '-' && (c > '9' || c < '0'))
	{
		c = getchar();
	}
	if(c == '-')
	{
		f = -1;
		c = getchar();
	}

	while(c >= '0' && c <= '9')
	{
		a = a * 10 + (c - '0');
		c = getchar();
	}

	return f * a;
}

long long m_read(long long m)
{
	char c = getchar();
	long long f = 1;
	long long a = 0;
	bool flag = 0;
	while(c != '-' && (c > '9' || c < '0'))
	{
		c = getchar();
	}
	if(c == '-')
	{
		f = -1;
		c = getchar();
	}

	while(c >= '0' && c <= '9')
	{
		a = a * 10 + (c - '0');
		if(a > m)
		{
			a = a % m;
			flag = 1;
		}
		c = getchar();
	}
	if(flag)
	{
		a += m;
	}
	return f * a;
}

long long tot = 0; 
long long t = 1;
long long n = 0, q = 0;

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

int kdl(int a, int b, int m)
{
	long long pm = phi(m); b = b % pm;
	if(pm <= b){
		return fast(a, b % pm + pm, m);
	}
	else if(gcd(a, m) == 1){
		return fast(a, b % pm, m);
	}
	else{
		return fast(a, b, m);
	}
}


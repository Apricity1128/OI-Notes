#include <bits/stdc++.h>
using namespace std;
const int MAXN_guanzhujiaran_dundunchifengkuangxingqisi=2004;
struct BigInt{
	bool a[2007];
};
BigInt operator &(BigInt x,BigInt y);
BigInt operator |(BigInt x,BigInt y);
BigInt operator ^(BigInt x,BigInt y);
BigInt operator <<(BigInt x,int k);
BigInt operator >>(BigInt x,int k);
BigInt operator +(BigInt x,BigInt y);
bool operator >(BigInt x,BigInt y);
bool operator <(BigInt x,BigInt y);
bool operator >=(BigInt x,BigInt y);
bool operator <=(BigInt x,BigInt y);
bool operator ==(BigInt x,BigInt y);

bool Query(int x,BigInt y);
BigInt Solve(int n,int m);
BigInt Init_BigInt(char *s);


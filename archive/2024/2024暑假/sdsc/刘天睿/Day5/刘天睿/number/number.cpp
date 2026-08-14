#include <bits/stdc++.h>
#include "number.h"
using namespace std;
char s[2013];
void init() {
	for(int i=0;i<=2009;++i)
	s[i]='0';
}
BigInt Solve(int n,int m)
{
	init();
	s[0]='1';
	BigInt _1=Init_BigInt(s);
	init();
	BigInt x=Init_BigInt(s);
	for(int i=1;i<=n;i++) {
		init();
		for(int j=m-1;j>=0;j--) {
			s[j]='1';
			if(Query(i,Init_BigInt(s))) {
				s[j]='1';
			}else{
				s[j]='0';
			}
		}
		BigInt t=Init_BigInt(s);
		if(t+_1>x) {
			x=(t+_1);
		}
	}
	return x;
}




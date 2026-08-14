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
	BigInt x=Init_BigInt(s);
	for(int i=1;i<=n;i++) {
		init();
		for(int j=m;j>=1;j--) {
			s[j]=1;
			if(Query(i,Init_BigInt(s))) {
				s[j]=1;
			}else{
				s[j]=0;
			}
		}
		if(Init_BigInt(s)>x) {
			x=Init_BigInt(s);
		}
	}
	return x;
}




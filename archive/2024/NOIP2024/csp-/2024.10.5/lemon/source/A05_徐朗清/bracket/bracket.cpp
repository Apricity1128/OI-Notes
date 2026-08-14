#include<iostream>
#include<algorithm>
#include<iomanip>
#include<cstring>
#include<cstdio>
#include<cmath>
#include<vector>
using namespace std;
const int N=6e5+5;
long long t,n;
string s;
int main() {
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
	scanf("%lld",&t);
	while(t--) {
		scanf("%lld",&n);
		cin>>s;
		long long ans=0;
		if(s[0]!=s[1])
			for(int i=1;i<=n;i++)
				if(s[i-1]==')') ans=ans+n-i+1;
				else ans=ans+(n-i+1)/2;
		else 
			for(int i=1; i<=n; i++) ans=ans+(long long)(i*(n-i+1));

		printf("%lld\n",ans);
	}
	return 0;
}

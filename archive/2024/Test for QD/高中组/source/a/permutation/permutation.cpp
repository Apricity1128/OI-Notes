#include<cstdio>
#include<iostream>
using namespace std;
const long long MD=1e9+7;
int a,b,c,d;
long long gcd(long long a,long long b){
	if(b==0)return a;
	return gcd(b,a%b);
}
int main(){
	freopen("permutation.in","r",stdin);
	freopen("permutation.out","w",stdout);
	int T;
	scanf("%d",&T);
	while(T--){
		scanf("%d%d%d%d",&a,&b,&c,&d);
		long long s1=1,s2=1;
		for(int i=a;i<=b;i++)s1=1ll*s1*i;
		for(int i=c;i<=d;i++)s2=1ll*s2*i;
		printf("%lld\n",gcd(s1,s2)%MD);
	}
	return 0;
}

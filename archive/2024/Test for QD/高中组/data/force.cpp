#include<cstdio>
#include<iostream>
#define int __int128
using namespace std;
const int MD=1e9+7;
int a,b,c,d;
int gcd(int a,int b){
	if(b==0)return a;
	return gcd(b,a%b);
}
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void opt(int x) {
	if(x<10) {
		putchar(x+'0');
	}else{
		opt(x/10);putchar(x%10+'0');
	}
}
signed main(){
	freopen("permutation.in","r",stdin);
	freopen("force.out","w",stdout);
	int T=read();
	while(T--){
		a=read(),b=read(),c=read(),d=read();
//		scanf("%d%d%d%d",&a,&b,&c,&d);
		int s1=1,s2=1;
		for(int i=a;i<=b;i++)s1=(int)1*s1*i;
		for(int i=c;i<=d;i++)s2=(int)1*s2*i;
		opt(gcd(s1,s2)%MD);
		putchar('\n');
//		printf("%lld\n",gcd(s1,s2)%MD);
	}
	return 0;
}

#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("d.in","r",stdin);
	freopen("d.out","w",stdout);
}
const int N=7*3e3,M=7*200,B=110;
int dp[8][N][M];
int n,m,g,f;
int calc(int p,int q){
	int t=ceil((f*1.0)/(p*1.0*(1.0+(q*1.0/100)*1.0)))-1;
	int lif=200*t*t+200*t;
	return lif;
}
struct node{
	int a,b,c;
}s[B];
int main(){
	fil();
int T=read();
while(T--){
	n=read(),m=read(),g=read(),f=read();
	int k=0;
	for(int i=1;i<=n;i++) {
		int a=read(),b=read(),c=read();
		m+=c,g+=a,k+=b;
		s[i]=(node){a,b,c};
	}
	int mm=calc(g,k);
	if(mm<=m) {
		cout<<"YES\n";
	}else{
		printf("NO\n");
	}
}
	return 0;
}


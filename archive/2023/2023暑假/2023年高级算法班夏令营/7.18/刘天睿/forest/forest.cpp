#include <bits/stdc++.h>
#define ll long long
#define int ll
using namespace std;
const int N=5e5+100;
ll read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
void file(){
	freopen("forest.in","r",stdin);
	freopen("forest.out","w",stdout);
}
int pos[N],f[N],dp[N],las[N];
signed main(){
int T;
cin>>T;
	f[0]=1;
	f[1]=1;
	f[2]=2;
	for(int i=3;i<=2*5000;i++) {
		f[i]=f[i-1]+f[i-2];
	}
while(T--) {
	int n=read(),m=read();
	for(int i=1;i<=2*n;i++) {
		v[i]=read();
	}
	while(m--){
		int a=read(),b=read();
		swap(v[a],v[b]);
		for(int i=1;i<=2*n;i++) {
			if(pos[v[i]]==0){
				las[i]=1;	
				pos[v[i]]=i;
			}
			if(!las[i]) dp[i]=dp[i-1]+dp[i-2];
			else if(pos[v[i]]==i-1) dp[i]=dp[i-2];
			else if(pos[v[i]]==i-2) dp[i]=dp[i-1]-dp[i-2];
			else dp[i]=(dp[i-1]-dp[pos[v[i]]]*f[i-1-pos[v[i]]])+(dp[i-2]-dp[pos[v[i]]]*f[i-2-pos[v[i]]]);
		}
	}
}
	return 0;
}


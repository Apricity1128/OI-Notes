#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int x=0,y=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')y=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*y;
}
const int N=105;
int n,q,a[N],f[10305],g[5*N];
signed main(){
	freopen("divide.in","r",stdin);
	freopen("divide.out","w",stdout);
	n=read(),q=read();
	for(int i=1;i<=n;i++)a[i]=read(),f[i]=a[i];
	for(int i=n+1;i<=10300;i++)f[i]=2e18;
	for(int i=n+1;i<=10300;i++){
		for(int j=1;j<=(i+1)/2;j++){
			f[i]=min(f[i],f[j]+f[i-j]);
		}
	}
	for(int i=1;i<=n;i++){
		if(i<=n)g[i]=a[i];
		else g[i]=2e18;
		for(int j=1;j<i;j++){
			g[i]=min(g[i],g[j]+g[i-j]);
			//g_i:前i个数中最弱两个加起来。 
		}
	}
	while(q--){
		int qs=read(),ans=2e18;
		for(int i=1;i<=n;i++){
			int nd=max((qs-10000)/i,(int)0);
			ans=min(ans,f[qs-nd*i]+g[i]*nd);
		}
		printf("%lld\n",ans);
	}
	return 0;
}
/*
3 2
2 3 6
6
10
*/

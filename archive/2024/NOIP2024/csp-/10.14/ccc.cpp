#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+500,mod=998244353;
int f[N],siz[N];
int find(int x) {
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int a[N],b[N],g[N],fac[N];
signed main(){
//	fil();
	int n=read();
	fac[0]=1;
	for(int i=1;i<=n;i++) a[i]=read(),f[i]=i,siz[i]=1,fac[i]=fac[i-1]*i%mod;
	int sum=0,cnt=0;
	for(int i=1;i<=n;i++) {
		if(a[i]==-1) {
			//
//			sum++;
		}else{
			int x=find(a[i]),y=find(i);
			if(x==y) {
				// huan
				cnt++;
				continue;
			}
			f[x]=y;
			siz[y]+=siz[x];
			
		}
	}	
	for(int i=1;i<=n;i++) {
		if(a[i]==-1) b[++sum]=siz[find(i)],printf("%lld\n",b[sum]);
		// tree
	}
	
	int ans=cnt*ksm(n,sum);
	//g[i]=\sum g[i-1]*cnt[k]
	g[0]=1;
	for(int i=1;i<=sum;i++) {
		for(int j=i;j;j--) g[j]=(g[j]+g[j-1]*b[i]%mod)%mod;
	} 
	for(int i=1;i<=sum;i++) {
		ans=(ans+g[i]*fac[i-1]%mod*ksm(n,sum-i)%mod)%mod;
	}
	cout<<ans<<endl;
	//ans=\sum g[i]*

	return 0;
}


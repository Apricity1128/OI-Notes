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
//	freopen("call3.in","r",stdin);
//	freopen("data.out","w",stdout);
}
const int N=2e5+5,mod=998244353;
int a[N],mul[N],deg[N],out[N],n,b[N],f[N],c[N];
pii upd[N];
vector<int>s[N],g[N];
signed main(){
	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int m=read();
	for(int i=1;i<=m;i++) {
		int op=read();
		if(op==1) {
			int pos=read(),val=read();
			upd[i]=pii(pos,val);
			mul[i]=1;
		}
		if(op==2) {
			mul[i]=read();
		}
		if(op==3) {
			int c=read();
			mul[i]=1;
			for(int j=1;j<=c;j++) {
				int x=read();s[i].push_back(x);
				deg[x]++;
				g[x].push_back(i);out[i]++;
			}
		}
	}
	queue<int>q;
	for(int i=1;i<=m;i++) {
		if(out[i]==0) q.push(i);
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		for(int y:g[x]) {
			mul[y]=mul[y]*mul[x]%mod;
			out[y]--;
			if(out[y]==0) q.push(y);
		}
	}
	int Q=read(),tag=1;
	for(int i=1;i<=Q;i++) b[i]=read();
	for(int i=Q;i>=1;i--){
		f[b[i]]=(f[b[i]]+tag)%mod;
		c[b[i]]=f[b[i]],tag=tag*mul[b[i]]%mod;
	} 
	for(int i=1;i<=n;i++) a[i]=a[i]*tag%mod;
	for(int i=1;i<=m;i++) {
		if(deg[i]==0) q.push(i);
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
		int tag=1;
		a[upd[x].fi]+=upd[x].se*f[x]%mod;a[upd[x].fi]%=mod;
		for(int i=s[x].size()-1;i>=0;i--) {
			int y=s[x][i];
			f[y]+=(f[x])*tag%mod;f[y]%=mod;
			tag=tag*mul[y]%mod;
			deg[y]--;
			if(deg[y]==0) q.push(y);
		}
	}
	for(int i=1;i<=n;i++) printf("%lld ",a[i]%mod);
	return 0;
}


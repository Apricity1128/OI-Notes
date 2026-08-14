#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("ex_triple3.in","r",stdin);
//	freopen("data.out","w",stdout);
}
const int N=5e5+5,M=2e7+5;
int n,cnt;
int sum[M],trans[M][2],ed[33][2],a[N];
ll res[M];
inline ll insert() {
    int u=0;ll _res=0;
    for(int i=0;i<=30;i++) {
        if(!trans[u][a[i]]) {
            trans[u][a[i]]=++cnt;
        }
        int tmp=trans[u][a[i]^1];
        _res+=1ll*(1ll*sum[tmp]*(sum[tmp]-1)/2ll+1ll*sum[tmp]*(ed[i][a[i]^1]-sum[tmp])-1ll*res[tmp]);
        res[trans[u][a[i]]]+=(ed[i][a[i]]-sum[trans[u][a[i]]]),sum[trans[u][a[i]]]++,ed[i][a[i]]++;
        u=trans[u][a[i]];
    }
    return _res;
}
int main() {
//	fil();
	n=read();
	ll ans=0;
	for(int i=1;i<=n;i++) {
		int x=read();
		for(int j=30;j>=0;j--,x=x/2) a[j]=x&1;
		ans+=insert();
	}
	printf("%lld\n",ans);
    return 0;
}

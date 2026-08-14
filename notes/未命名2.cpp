#include <bits/stdc++.h>
#define int long long
#define db if(0)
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
const int N=3e5+5;pii a[N];
int sum[N],s2[N];
bool cmp(pii a,pii b) {
	if(a.se==b.se) {
		return a.se-a.fi>b.se-b.fi;
	}
	return a.se>b.se;
}
void work() {
	//init
	int n=read(),k=read(),ans=0;
	for(int i=1;i<=n;i++) a[i].fi=read(),sum[i]=s2[i]=0;
	for(int i=1;i<=n;i++) a[i].se=read();
	sort(a+1,a+1+n,cmp);
	int tot=0;
	priority_queue<int>q;
	for(int i=1;i<=n;i++) {
		if(q.size()<k) {
			q.push(a[i].fi),tot+=a[i].fi;
		}else{
			if(!q.empty())if(a[i].fi<q.top()) tot-=q.top(),q.pop(),tot+=a[i].fi,q.push(a[i].fi);
		}
		sum[i]=tot;
	}
	tot=0;
	for(int i=n;i>=k;i--) {
		ans=max(ans,-sum[i]+tot);
		tot+=max(0ll,a[i].se-a[i].fi);
	}
	printf("%lld\n",ans);
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}

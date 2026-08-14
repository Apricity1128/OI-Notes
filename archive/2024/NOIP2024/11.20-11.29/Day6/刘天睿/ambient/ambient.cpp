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
	freopen("ambient.in","r",stdin);
	freopen("ambient.out","w",stdout);
}
const int N=3e5+500;
int v[N],a[N],sum[N],n,q;
signed main(){
	fil();
	n=read(),q=read();int m=3e5+5;
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=q;i++) {
		int op=read(),l=read(),r=read();
		int len=r-l+1;
		if(op==3) {
			int ans=1e9+4;
			int tag=1;
			if(l==r) {
				puts("0");continue;
			}
			for(int j=l;j<r;j++) if(a[j]!=a[j+1]) tag=0;
			if(tag==1) {
				puts("0");continue;
			}
			for(int j=l;j<=r;j++) {
				int tmp=a[j];
				int cnt=0;
				while(1) {
					if(tmp>m) tmp=sqrt(tmp),cnt++;
					v[tmp]++;sum[tmp]+=cnt;cnt++;
					if(v[tmp]==len) {
						ans=min(ans,sum[tmp]);
					}	
					if(tmp==1) break;
					tmp=sqrt(tmp);
				}
			}
			for(int j=l;j<=r;j++) {
				int tmp=a[j];
				while(1) {
					if(tmp>m) tmp=sqrt(tmp);
					v[tmp]=sum[tmp]=0;
					if(tmp==1) break;
					tmp=sqrt(tmp);
				}
			}
			cout<<ans<<"\n";
		}
		if(op==1) {
			int v=read();for(int j=l;j<=r;j++) a[j]+=v;
		}else if(op==2) {
			int v=read();for(int j=l;j<=r;j++) a[j]=v;
		}
	}
	return 0;
}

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
const int N=2e5+5500;
int a[N];
pii b[N];
bool cmp(pii a,pii b) {
	return a.fi<b.fi;
}
void work() {
	int n=read(),m=read();
	for(int i=0;i<=n+10;i++) a[i]=b[i].fi=b[i].se=0;
	for(int i=1;i<=n;i++) b[i].fi=read();
	for(int i=1;i<=n;i++) {
		b[i].se=read();
	}
	sort(b+1,b+1+n,cmp);
	int ans=0;
	for(int i=1;i<=n;i++) {
		if(b[i].fi>m) continue;
		int k=min(b[i].se,m/b[i].fi);
		ans=max(ans,k*b[i].fi);
		if(b[i].fi==b[i+1].fi-1) {
			int t=b[i].fi;
			int x=b[i].se,y=b[i+1].se;
			if(x*t+y*(t+1)<=m) {
				ans=max(ans,x*t+y*(t+1));
			} else{
				int cnt1=min(x,m/t);
				int cnt2=min(y,(m-cnt1*t)/(t+1));
				int l=0,r=min(cnt1,min(y,m/(t+1))-cnt2),mid,res;
				while(l<=r) {
					mid=l+r>>1;
					if((cnt1-mid)*t+(cnt2+mid)*(t+1)<=m) {
						res=mid;
						l=mid+1;
					}else{
						r=mid-1;
					}
				}
				r=res;
				ans=max(ans,(cnt1-r)*t+(cnt2+r)*(t+1));
//				if(m%t>y) {
//					//
//					cout<<1<<endl;
//					int cnt2=min(y,m/(t+1));
//					int cnt1=min(x,(m-cnt2*(t+1))/(t));
//					ans=max(ans,cnt2*(t+1)+cnt1*t);
//					
//				}else {
//					cout<<2<<endl;
//					int _mo=min(m%t,m/(t+1));
//					cout<<_mo<<endl;
//					int cnt1=min((m-_mo*(t+1))/t,x);
//					int cnt2=min(y,(_mo+(m-cnt1*t-_mo*(t+1))/(t+1)));
//					cout<<cnt1<<" "<<cnt2<<endl;
//					ans=max(ans,cnt2*(t+1)+cnt1*t);
//				}
			}
		}
	}
	cout<<ans<<endl;
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}


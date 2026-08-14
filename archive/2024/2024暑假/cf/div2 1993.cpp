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
const int N=5e5+5;
int a[N],cnt[N];
bool check(int mid) {
	for(int i=1;i<=n;i++) {
		if(a[i]>=mid) b[i]=1;
		else b[i]=-1;
	}
	for(int i=1;i<=n;i++) {
		if()
	}
}
void work() {
	int n=read(),k=read();
	int maxx=0;
	for(int i=1;i<=n;i++) a[i]=read(),maxx=max(maxx,a[i]);
	int l=0,r=maxx,res=0;
	while(l<=r) {
		int mid=l+r>>1;
		if(check(mid)) {
			res=mid;
			l=mid+1;
		}else{
			r=mid-1;
		}
	}
	while()
	for(int i=1;i<=n;i++) {
		if(a[i]+)
	}
}

signed main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}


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
const int N=1e6+5;
int a[N],sum=0,n; 
bool check(int x) {
	int l=a[n]-x,r=a[1],res=-1e12;
	while(l<=r) {
		int mid=(l+r)/2ll;
		if(n*mid+x<=sum) {
			res=mid;
			l=mid+1;
		}else{
			r=mid-1;
		}
	}
//	cout<<x<<" "<<res<<endl;
//	if(res+x<a[n]) return 0;
	return sum<=(n*res+(n-1)*x);
}
void work() {
	n=read();
	sum=0;
	int mx=0,mn=1e13;
	for(int i=1;i<=n;i++) a[i]=read(),sum+=a[i],mx=max(mx,a[i]),mn=min(mn,a[i]);
	if(n==1) return puts("0"),void();
	if(n==2) {
		if(a[1]<a[2]) cout<<a[2]-a[1]<<"\n";
		else {
			if(sum%2==0) cout<<0<<"\n";
			else cout<<1<<endl;
		}
		return ;
	}
	int l=0,r=mx-mn,res=-1;
	if(check(0)) return puts("0"),void();
	while(l<=r) {
		int mid=(l+r)/2ll;
		if(check(mid)) {
			r=mid-1;
			res=mid;			
		}else{
			l=mid+1;
		}
	}
	cout<<res<<endl;
}
signed main(){
//	fil();
	int T=read();while(T--) work();
	return 0;
}


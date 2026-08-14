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
const int N=5e5+50;
int a[N],dp[N][2];
int sum,k,n;
bool check(int mid) {
	if((sum+mid-1)/mid*mid>sum+k) {
				return 0;
	}
	if(a[n]>((sum+k)/mid)) {
		return 0;	
	}
	return 1;
}
void work() {
	n=read(),k=read();
	sum=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();sum+=a[i]; 
	}
	sort(a+1,a+1+n);
	int l=1,r=n,res=-1;
	while(l<=r) {
		int mid=(l+r)/2;
		if(check(mid)) {
			res=mid;
			l=mid+1;
		}else{
			r=mid-1;
		}
	}
	cout<<res<<"\n";
}
signed main() {
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}


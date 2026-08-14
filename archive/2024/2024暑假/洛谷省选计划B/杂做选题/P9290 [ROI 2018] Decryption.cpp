#include <bits/stdc++.h>
#define ll long long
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
int mn[N][20],mx[N][20];
int qry_max(int l,int r) {
	int k=log2(r-l+1);
	return max(mx[l][k],mx[r-(1<<k)+1][k]);
}
int qry_min(int l,int r) {
	int k=log2(r-l+1);
	return min(mn[l][k],mn[r-(1<<k)+1][k]);
}
int a[N],dp[N];
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) mn[i][0]=mx[i][0]=a[i];
	for(int i=1;i<=19;i++) {
		for(int j=1;j+(1<<i)-1<=n;j++) {
			mx[j][i]=max(mx[j][i-1],mx[j+(1<<(i-1))][i-1]);
			mn[j][i]=min(mn[j][i-1],mn[j+(1<<(i-1))][i-1]);
		}
	} 
	for(int i=1;i<=n;i++) {
		int l=1,r=i,res=-1;
		while(l<=r) {
			int mid=l+r>>1;
			if(qry_max(mid,i)<=a[i]) {
				r=mid-1;res=mid;
			}else l=mid+1;
		}
//		cout<<i<<" "<<res<<" ";
		int t=qry_min(res,i);
		l=res,r=i;
		int tmp=res;
		res=-1;
		while(l<=r) {
			int mid=l+r>>1;
			if(qry_min(tmp,mid)==t) {
				res=mid,r=mid-1;
			}else{
				l=mid+1;
			}
		}
//		cout<<res<<endl;
		dp[i]=dp[res-1]+1;
//		cout<<dp[i]<<endl;
	}
	cout<<dp[n];
	
	return 0;
}


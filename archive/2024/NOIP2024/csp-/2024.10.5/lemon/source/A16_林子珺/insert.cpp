#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
const int N=5e6+10,INF=0x3f3f3f3f3f3f3f3f,mod=1e9+7;
int n,m,a[N],A;
int mx1[N],mx2[N];
int pre[N],suc[N];
int q[N],L,R;
signed main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n>>m>>A;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<m;i++){
		while(R>L&&a[q[R-1]]<a[i])R--;
		q[R++]=i;
	}
	for(int i=m;i<=n;i++){
		while(R>L&&a[q[R-1]]<a[i])R--;
		q[R++]=i;
		while(L<R&&q[L]<i-m+1)L++;
		mx1[i]=a[q[L]];
	}
	memset(q,0,sizeof(q));
	L=R=0;
	for(int i=1;i<m-1;i++){
		while(R>L&&a[q[R-1]]<a[i])R--;
		q[R++]=i;
	}
	for(int i=m-1;i<=n;i++){
		while(R>L&&a[q[R-1]]<a[i])R--;
		q[R++]=i;
		while(L<R&&q[L]<i-(m-1)+1)L++;
		mx2[i]=a[q[L]];
	}
	for(int i=1;i<=n;i++)pre[i]=pre[i-1]+mx1[i];
	for(int i=n;i>=1;i--)suc[i]=suc[i+1]+mx1[i];
	for(int i=m-1;i<=n;i++)if(mx2[i])mx2[i]=max(mx2[i],A);
	for(int i=1;i<=n;i++)mx2[i]+=mx2[i-1];
	int ans=0,val=0,id;
	for(int i=0;i<=n;i++){
		int l=i,r=i+m-1;
		val=mx2[min(n,r)]-mx2[max(0ll,l-1)];
		ans=max(ans,pre[l]+val+suc[min(r+1,n+1)]);
	}
	cout<<ans<<endl;
	return 0;
}

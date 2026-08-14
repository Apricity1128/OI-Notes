#include<bits/stdc++.h>
using namespace std;
const int N=4e5+5;
int n,m,k,l,r;
int a[N],cnt,c[N];
int ans[N];
bool vis[N];
int q[N],L=1,R;
void fil(){
	freopen("photo.in","r",stdin);
	freopen("force.out","w",stdout);
}
int main() {
	fil();
	memset(c,-1,sizeof(c));
	scanf("%d%d%d",&n,&m,&k);vis[0]=1;
	for(int i=0;i<n;a[i+n]=a[i],i++) scanf("%d",&a[i]);
	for(int i=k;i;i=(i+k)%n) vis[i]=1;
	for(int i=0;i<n+k;i++) {
		if(vis[i]) q[++R]=i;
		while(L<=R&&i-q[L]>=k) L++;
		ans[a[i]]+=(R-L+1);
		l=L,r=R;
		while(l<=r) {
			int mid=l+r>>1;
			if(c[a[i]]>=q[mid]) l=mid+1;
			else r=mid-1;
		}
		ans[a[i]]-=(r-L+1);
		c[a[i]]=i;
	}
	for(int i=1;i<=m;i++) printf("%d ",ans[i]); 
} 

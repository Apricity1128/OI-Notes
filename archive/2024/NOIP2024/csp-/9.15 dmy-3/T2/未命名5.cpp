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
	freopen("ex_B4.in","r",stdin);
	freopen("data.out","w",stdout);
}
struct node{
	int val,x,y,z;
	bool operator < (node b) const{
		return val>b.val;
	}
};
int n,k,l,r;
const int N=3e5+50;
int a[N],sum[N];
priority_queue<node>q;
signed main(){
//	fil();
	n=read(),k=read(),l=read(),r=read();
	for(int i=1;i<=n;i++) a[i]=read();
	sort(a+1,a+1+n);
	for(int i=1;i<=n;i++) 	sum[i]=sum[i-1]+a[i];
	for(int i=n-r;i<=n-l;i++) q.push(node{sum[i],i,n+1,n+1});
	int ans=0;
	while(k--) {
		node u=q.top();q.pop();
		ans+=(sum[n]-u.val);
		if(u.y<u.z-1) q.push(node{u.val-a[u.y]+a[u.y+1],u.x,u.y+1,u.z});
		if(u.x>=1&&u.x<u.y-1) {
			q.push(node{u.val+a[u.x+1]-a[u.x],u.x-1,u.x+1,u.y});
		}
	}
	cout<<ans<<endl; 
	return 0;
}


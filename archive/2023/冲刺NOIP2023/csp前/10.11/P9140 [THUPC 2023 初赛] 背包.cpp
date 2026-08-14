#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=55;
struct node{
	int v,c;
	double w;
}a[N];
struct nd{
	int v,w;
};
vector<nd>s[100050];
bool cmp(node a,node b){
	return a.w>b.w;
}
int d[100050],g[100050];
bool vis[100050];
void spfa(){
	queue<int>q;
	for(int i=1;i<100000;i++) d[i]=-1e18-100;
//	memset(d,-1,sizeof d);
	q.push(0);
	d[0]=0;
	vis[0]=1;
	while(!q.empty()) {
		int x=q.front();q.pop();
//		cout<<x<<endl;
		vis[x]=0;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d[y]<d[x]+w) {
				d[y]=d[x]+w;
				if(vis[y]) continue;
				q.push(y);
				vis[y]=1;
			}
		}
	}
}
signed main(){
//	freopen("a.in","r",stdin);
//	freopen("a.out","w",stdout);
	int n=read(),q=read();
	int v,c;
	double w;
	for(int i=1;i<=n;i++) v=read(),c=read(),w=(1.0*c)/(1.0*v),a[i]=node{v,c,w};
	sort(a+1,a+1+n,cmp);
	for(int i=0;i<a[1].v;i++) {
		for(int j=1;j<=n;j++) {
			s[i].push_back(nd{(i+a[j].v)%a[1].v,a[j].c-(i+a[j].v)/a[1].v*a[1].c});
//			cout<<a[j].c-(i+a[j].v)/a[1].v*a[1].c<<endl;
		}
	}
	spfa();
	for(int i=1;i<=q;i++) {
		int w=read();
		int ans=d[w%a[1].v];
		if(ans<-1e18) puts("-1");
		else printf("%lld\n",ans+(w/a[1].v)*a[1].c);
	}
	return 0;
}

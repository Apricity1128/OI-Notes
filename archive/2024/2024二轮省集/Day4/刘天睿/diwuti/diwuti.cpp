#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
void fil() {
//	freopen("diwuti.in","r",stdin);
	freopen("diwuti.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int calc(int x,int y) {
	return x*x+y*y;
}
int dx[4]={0,1,-1,0},dy[4]={1,0,1,-1};
vector<pii>v;
const int N=1e5+10;
int vis[N];
struct node{
	int u,v,w;
}e[N];
#define id(x,y) ((x-1)*m+y)
vector<int>s[N];
map<int,int>mp[N];
int main() {
	fil();
	int n=read(),m=read(),mod=read(),sum=0;
	for(int i=0;i<=n+m;i++) {
		for(int j=-(n+m);j<=n+m;j++) {
			if(n*n<=calc(i,j)&&calc(i,j)<(n+m)*(n+m)) {
				v.push_back(pii(i,j));
				mp[i][j]=++sum;
			}
		}
	}
	cout<<sum<<endl;
	for(int i=0;i<=n+m;i++) {
		for(int j=-(n+m);j<=n+m;j++) {
			if(mp[i][j]==0) cout<<0<<" ";
			else cout<<1<<" ";
		}
		cout<<endl;
	}
	for(int i=0;i<=n+m;i++) {
		for(int j=-(n+m);j<=n+m;j++) {
		}
	}
	return 0;
	int cnt=0;
	for(pii x:v) {
		for(int i=0;i<4;i++)
		if(vis[id(x.fi+dx[i],x.se+dy[i])]=1) {
			e[++cnt]=node{id(x.fi,x.se),id(x.fi+dx[i],x.se+dy[i])};
			s[id(x.fi,x.se)].push_back(id(x.fi+dx[i],x.se+dy[i]));
		}
	}
//	cout<<cnt<<endl;
	return 0;
}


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
const int N=5e5+500;
int d[N],inq[N];
struct node{
	int v,w;
};vector<node>s[N];
void add(int u,int v,int w) {
	s[u].push_back(node{v,w
	});
}

#define reaD read
signed main(){
	//fil();
	int h=reaD();
	int x=reaD(),y=read(),z=reaD();
	for(int i=0;i<x;i++) {
		add(i,(i+y)%x,y);add(i,(i+z)%x,z);
	}	
	if(x==1||y==1||z==1) {
		cout<<h<<endl;
		return 0;
	}
	queue<int>q;
	memset(d,0x3f,sizeof d);
	q.push(0);
	inq[0]=1;d[0]=1;
	while(!q.empty()) {
		int x=q.front();q.pop();
		inq[x]=0;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;if(!inq[y]) q.push(y),inq[y]=1;
			}
		}
	}
	int ans=0;
	for(int i=0;i<x;i++) {
		if(d[i]<=h)	ans+=(h-d[i])/x+1;
	}
	cout<<ans<<"\n";
	return 0;
}

#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
struct node{
	int v,w;
};
const int N=3010;
vector<node>s[N];
queue<int>q;
int d[N],vis[N];
int n,m,a[N*N];
void spfa(int st) {
	memset(d,0x3f,sizeof d);
	q.push(st);
	vis[st]=1;
	d[0]=0;
	while(!q.empty()) {
		int x=q.front();q.pop();
		vis[x]=0;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;
				if(vis[y]) continue;
				q.push(y);
				vis[y]=1;
			}
		}
	}
} 
int main() {
	n=read(),m=read();
	int cnt=0;
	for(int i=1;i<=n;i++) {
		a[++cnt]=read();
		int x=cnt;
		for(int j=1;j<=m;j++) {
			if(a[x]-j==1) {
				a[++cnt]=1;
				break;
			}
			a[++cnt]=a[x]-j;
		}
	}
	int len=3000;
	sort(a+1,a+1+cnt);
	if(a[1]==1) {
		puts("-1");
		return 0;
	}
	int tot=unique(a+1,a+1+cnt)-a-1;
//	for(int i=1;i<=tot;i++) cout<<a[i]<<" ";
	for(int i=2;i<=tot;i++) {
		for(int j=0;j<a[1];j++) {
			//add(j,(j+a[i])%a[1],a[i]);
			int to=(j+a[i])%a[1];
			s[j].push_back(node{to,a[i]});
//			cout<<j<<" "<<to<<" "<<a[j]<<endl;
//			s[to].push_back(node{j,a[j]});
		}
	}
	spfa(0);
	int maxx=0;
	for(int i=1;i<a[1];i++) {
		if(d[i]>=(1e9)) {
			puts("-1");
			return 0;
		}else{
			maxx=max(maxx,d[i]);
		}
	}
	cout<<maxx-a[1];
	return 0;
}


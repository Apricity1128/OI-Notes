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
const int N=2e3+5;
int dp[N],deg[N],v[N];
vector<int>s[N];
int main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int y=read();
		memset(v,0,sizeof v);
		int st,ed;
		for(int j=1;j<=y;j++) {
			int x=read();
			if(j==1) st=x;
			if(j==y) ed=x;
			v[x]=1;
		}
		for(int j=st;j<=ed;j++) {
			if(v[j]==0) s[j].push_back(i+n),deg[i+n]++;
			else s[i+n].push_back(j),deg[j]++;
		}
	}
	queue<int>q;
	for(int i=1;i<=n+m;i++) {
		if(deg[i]==0) {
			dp[i]=1;
			q.push(i);
		}
	}
	while(!q.empty()) {
		int x=q.front();q.pop();
//		cout<<"x:"<<x<<endl;
		for(int y:s[x]) {
//			cout<<y<<" "<<endl;
			deg[y]--;
			dp[y]=max(dp[y],dp[x]+1);
			if(deg[y]==0) {
//				cout<<"?"<<y<<endl;
				q.push(y);
			}
		}
	}
	int ans=0;
	for(int i=1;i<=n+m;i++) {
		ans=max(ans,dp[i]);
	}
	cout<<(ans+1)/2<<endl;
	return 0;
}


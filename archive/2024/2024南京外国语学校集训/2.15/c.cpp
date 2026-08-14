#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("anger.in","r",stdin);
	freopen("anger.out","w",stdout);
}
const int N=2e5+500;
#define pii pair<int,int>
set<int>s1[2];
set<pii>ban;
set<int>s[2][N];
int d[2][N];
signed main(){
	fil();
	int n=read(),m=read(),k=read(),s0=read(),t0=read();
	for(int i=1;i<=k;i++) {
		int u=read(),v=read();
		ban.insert({u,v});
		s[0][u].insert(v);s[1][v].insert(u);
	}
	queue<pii>q;
	for(int i=1;i<=n;i++) if(i!=s0) s1[0].insert(i);
	for(int i=1;i<=m;i++) if(i!=t0) s1[1].insert(i);
//	ban.insert({s0,t0});
	memset(d,0x3f,sizeof d);
	d[0][s0]=d[1][t0]=0;
	q.push(pii(0,s0));q.push(pii(1,t0));
	int cnt[2]={n,m};
	int ans=0;
	while(!q.empty()) {
		int k=q.front().first,x=q.front().second;q.pop();
	db	cout<<cnt[k^1]<<endl;
	db	cout<<k<<" "<<x<<" "<<(d[k][x]+1)*cnt[k^1]<<endl;
		ans+=(d[k][x]+1)*(cnt[k^1]);cnt[k]--;
		vector<int>v1,v2;
		for(int y:s1[k^1]) {
			if(s[k][x].find(y)!=s[k][x].end()) continue;
			s[k][x].erase(y);
			q.push(pii(k^1,y));d[k^1][y]=d[k][x]+1;
			v1.push_back(y);
		}
		for(int y:v1) s1[k^1].erase(y);
	}
	db cout<<ans<<endl;
//	return 0;
	for(auto x:ban) ans-=(min(d[0][x.first],d[1][x.second])>1e9?0:(min(d[0][x.first],d[1][x.second])+1)); 
	cout<<ans-1;
	return 0;
}
/*

3 4 3 3 1
1 1
2 3
3 4

*/

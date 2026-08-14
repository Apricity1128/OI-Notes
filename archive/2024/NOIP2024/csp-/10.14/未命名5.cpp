#include<bits/stdc++.h>
#define For(i,a,b) for(int i=(a);i<=(b);++i)
#define Rep(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;
inline int read()
{
	char c=getchar();int x=0;bool f=0;
	for(;!isdigit(c);c=getchar())f^=!(c^45);
	for(;isdigit(c);c=getchar())x=(x<<1)+(x<<3)+(c^48);
	if(f)x=-x;return x;
}

#define fi first
#define se second
#define pb push_back
#define mkp make_pair
typedef pair<int,int>pii;
typedef vector<int>vi;
#define maxn 600005
#define inf 0x3f3f3f3f
vector<pii>s[2];
int f[maxn][2][2],ans;
auto get(int j,int x){
	return lower_bound(s[j].begin(),s[j].end(),mkp(x+1,0));
}
void work() {
	int n=read(),k=read();
	ans=0;
	s[0].clear(),s[1].clear();
	for(int i=0;i<=n;i++) for(int j=0;j<2;j++) for(int k=0;k<2;k++) f[i][j][k]=inf;
	s[0].push_back(pii(-1,-1));s[1].push_back(pii(-1,-1));
	for(int i=1;i<=n;i++) {
		int l=read(),r=read(),typ=read();
		if(typ==1) s[0].push_back(pii(l,r));
		else s[1].push_back(pii(l,r));
	}
	sort(s[0].begin(),s[0].end());sort(s[1].begin(),s[1].end());
	f[s[0].size()>1&s[0][1].fi==0][0][0]=0;	
	for(int i=0;i<=n;i++) {
		for(int j=0;j<=1;j++) {
			for(int t=0;t<=1;t++) {
				if(f[i][j][t]>=inf) continue;
				int x=f[i][j][t];
				auto it=get(j,x);
				auto it1=--get(!j,x);
				if(it!=s[j].end()){
					auto it2=--get(!j,it->fi);
					bool same=it1==it2;
					f[i+1][j][t&same]=min(f[i+1][j][t&same],it->fi);
				}
				auto nxt=--get(!j,x+k);
				if((nxt==it1 && t) || (nxt->se<x+k)) ++nxt;
				if(nxt!=s[!j].end()) {
					auto it2=get(j,max(nxt->fi,x+k));
					bool same=it2==it;
					f[i+1][!j][same]=min(f[i+1][!j][same],max(nxt->fi,x+k));
				}
			}
			} if(ans<i) break;
		}
	

	cout<<ans<<endl;
}
signed main()
{	
	freopen("move3.in","r",stdin);
	int T=read();
	while(T--) work();
	return 0;
}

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
	freopen("move.in","r",stdin);
	freopen("move.out","w",stdout);
}
namespace sub1{
	void work() {
		
	}
}
#define inf 0x3f3f3f3f
#define N 600005

int n[2],k;
std::set<std::pair<int,int>> s[2];

inline std::set<std::pair<int,int>>::iterator fnd(int o,int x){
	return s[o].lower_bound({x+1,0});
}

int f[N][2][2];
inline void chk(int &x,int y){
	x=std::min(x,y);
}

int ans;

int main(){
	scanf("%d%d%d",&n[0],&n[1],&k);
	s[0].emplace(-1,-1),s[1].emplace(-1,-1);
	for(int i=1;i<=n[0]+n[1];i++){
		int l,r;
		scanf("%d%d",&l,&r);
		s[i>n[0]].emplace(l,r-1);
	}
	memset(f,0x3f,sizeof(f));
	f[!std::prev(fnd(0,0))->first][0][0]=0;
	for(int i=0;i<=n[0]+n[1];i++) for(int o=0;o<2;o++) for(int t=0;t<2;t++) if(f[i][o][t]<inf){
		int x=f[i][o][t];
		auto u=std::prev(fnd(o^1,x)),v=fnd(o,x);
		if(v!=s[o].end())
			chk(f[i+1][o][std::prev(fnd(o^1,v->first))==u?t:0],v->first);
		auto w=std::prev(fnd(o^1,x+k));
		if(w->second<x+k||(t&&w==u))
			w++;
		if(w!=s[o^1].end()){
			int y=std::max(x+k,w->first);
			chk(f[i+1][o^1][fnd(o,y)==v],y);
		}
		ans=i;
	}
	printf("%d\n",ans);
}
void work() {
	n=read(),k=read();
	for(int i=1;i<=n;i++) {
		int l=read(),r=read(),typ=read();
		if(typ==1) a.push_back(pii(l,r));
		else b.push_back(pii(l,r));
	}
	for(int i=1;i<=n;i++) {
		
	}
}
int main(){
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}


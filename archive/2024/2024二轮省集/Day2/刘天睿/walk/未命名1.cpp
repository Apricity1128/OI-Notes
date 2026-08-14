#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("walk.in","r",stdin);
	freopen("walk.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,m; 
const int N=5e6+505;
int cur[N],cnt=-1,ans[N];
vector<int>s[N];
int fa[N],f[N];
int rec,rec2; 
void find_fa(int x,int fa){
	f[x]=fa;
	for(int y:s[x]) {
		if(y==fa) continue;
		find_fa(y,x);
	}
}
int id_fa[N],B;
set<int>st;
int cur1;
#define ull unsigned long long
ull h,mi[N],rnd[N];
map<ull,int>mp[N];
int _find;
void dfs1(int x,int fa) {
	if(_find==1) return ;
	cnt++;
	if(mp[x][h]==0) {
		mp[x][h]=cnt;
	}else{
		rec=mp[x][h],rec2=cnt;
		_find=1;
		return ;
	}
	if(cnt>B) return ;
//	if(x==1&&st.size()==(n-1)&&rec==0) {
//		rec=cnt;
//		cur1=cur[x];
//	}
//	else if(x==1&&st.size()==(n-1)&&cur[x]==cur1&&rec!=0&&rec2==0) {
//		rec2=cnt;
//	}
	if(cnt<=N-10) ans[cnt]=x;
	h=h-1ull*cur[x]*mi[n-x]*rnd[x];
	cur[x]=cur[x]%s[x].size()+1;
	h=h+1ull*cur[x]*mi[n-x]*rnd[x];
//	if(x!=1&&cur[x]==id_fa[x]&&st.find(x)==st.end()) st.insert(x);
//	if(x!=1&&cur[x]!=id_fa[x]&&st.find(x)!=st.end()) st.erase(x);
	int y=s[x][cur[x]-1];
	dfs1(y,x);
}
mt19937 mt(time(NULL));
signed main() {
	fil();
	n=read(),m=read();
	B=3e6+10;
	h=0;
	mi[0]=1;
	for(int i=1;i<=n;i++) mi[i]=mi[i-1]*19937;
	for(int i=1;i<=n;i++) {
		rnd[i]=mt();
		cur[i]=1;
		h=h*19937+cur[i]*rnd[i];
		int k=read();
		for(int j=1;j<=k;j++) {
			int v=read();s[i].push_back(v);
		}
	}
	find_fa(1,0);
	for(int i=1;i<=n;i++) {
		for(int j=0;j<s[i].size();j++) {
			if(s[i][j]==f[i]) id_fa[i]=j+1;
		}
	}
	for(int i=1;i<=n;i++) {
		if(cur[i]==id_fa[i]) st.insert(i);
	}
	while(cnt<=B&&_find==0) {
		dfs1(1,0);
	} 
	for(int i=1;i<=m;i++) {
		int v=read();
		if(v<=rec) {
			cout<<ans[v]<<"\n";
		}else{
			int p=rec2-rec;
			int q=(v-rec)%p;
			cout<<ans[rec+q]<<"\n";
		} 
	}
	return 0;
}
//h--h 

#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("walk3.in","r",stdin);
	freopen("data_3.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,m; 
const int N=1e6+505;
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
void dfs1(int x,int fa) {
	cnt++;
	if(cnt>B) return ;
	if(x==1&&st.size()==(n-1)&&cur[x]==1&&rec==0) {
		rec=cnt;
	}
	else if(x==1&&st.size()==(n-1)&&cur[x]==1&&rec!=0&&rec2==0) {
		rec2=cnt;
	}
	if(cnt<=N-10) ans[cnt]=x;
	cur[x]=cur[x]%s[x].size()+1;
	if(x!=1&&cur[x]==id_fa[x]&&st.find(x)==st.end()) st.insert(x);
	if(x!=1&&cur[x]!=id_fa[x]&&st.find(x)!=st.end()) st.erase(x);
	int y=s[x][cur[x]-1];
	dfs1(y,x);
}
signed main() {
	fil();
	n=read(),m=read();
	B=20*n;
	for(int i=1;i<=n;i++) {
		cur[i]=1;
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
	while(cnt<=(B)) {
		dfs1(1,0);
	} 
//	cout<<rec<<" "<<rec2<<endl;
	for(int i=1;i<=B;i++) {
		cout<<i<<" "<<ans[i]<<"\n";
	}
	return 0;
	for(int i=1;i<=m;i++) {
		int v=read();
		if(v<=B) {
			cout<<ans[v]<<"\n";
		}else{
			int p=rec2-rec;
			int q=(v-rec)%p;
			cout<<ans[rec+q]<<"\n";
		} 
	}
	return 0;
}


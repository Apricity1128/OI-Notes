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
const int N=3e5+500;
vector<int>vec,s[N];
int head[N];
void dfs(int x) {
	vec.push_back(x);
	for(int i=head[x];i<s[x].size();i=head[x]) {
		int y=s[x][i];
		head[x]=i+1;
		dfs(y);
	}
}
int ru[N],chu[N];
int st,ed;
signed main(){
	//fil();
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);ru[v]++;chu[u]++;
	}
	for(int i=1;i<=n;i++) sort(s[i].begin(),s[i].end());
	for(int i=1;i<=n;i++) {
		if(ru[i]==chu[i]) {
		}else if(ru[i]==chu[i]+1) {
			if(!ed) ed=i;
			else return puts("No"),0;
		}else if(chu[i]==ru[i]+1) {
			if(!st) st=i;
			else return puts("No"),0;
		}else {
			return puts("No"),0;
		}
	}
	if(st==0) st=1;
	dfs(st);
	for(int x:vec) cout<<x<<" ";
	return 0;
	for(int i=vec.size()-1;i>=0;i--) cout<<vec[i]<<" ";
	return 0;
}

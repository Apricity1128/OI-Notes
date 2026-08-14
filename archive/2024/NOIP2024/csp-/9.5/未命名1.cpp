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
	freopen("P2661_2.in","r",stdin);
//	freopen("data.out","w",stdout);
}
stack<int>st;
const int N=5e5+50;
int vis[N],del[N],sum,n,ans,ins[N];
vector<int>s[N];
void dfs(int x) {
	if(vis[x]) return ;
	vis[x]=1;
	ins[x]=1;
	st.push(x);
	for(int y:s[x]) {
		if(!vis[y]) dfs(y);
		else if(!del[y]){
			int sum=0,tag=0;
			while(st.size()) {
				int t=st.top();st.pop();
				ins[t]=0;del[t]=1;
				if(t==y) {
					tag=1;
				}
				if(tag==0) sum++;
			}
			ans=min(ans,sum+1);
			continue;
		}
	}
	if(ins[x]) st.pop();
	del[x]=1;
}
int main(){
//	fil();
	n=read();
	ans=1e9; 
	for(int i=1;i<=n;i++) {
		int x=read();
		s[i].push_back(x);
	} 
	for(int i=1;i<=n;i++) {
		if(!vis[i]) {
			dfs(i);			
		}
	}
	cout<<ans<<endl;
	return 0;
}
/*
13
2 5 7 4 
*/

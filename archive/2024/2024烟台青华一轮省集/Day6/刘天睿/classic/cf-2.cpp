#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
stack<int>st;
vector<int>vec,s[2000000];
int vis[2000000],tag=1;
void dfs(int x) {
	st.push(x);
	vis[x]=1;
	for(int y:s[x]) {
		if(!vis[y]) dfs(y);
		else {
			while(!st.empty()) {
				int t=st.top();st.pop();
				vec.push_back(t);
				if(y==t) {
					tag=0;
					break;					
				}
			}
		}
		if(tag==0) return ;
	}
	st.pop();
}
void work() {
	int n=read();tag=1;
	while(!st.empty()) st.pop();
	for(int i=1;i<=n;i++) s[i].clear(),vis[i]=0;
	for(int i=1;i<=n;i++) 
	{	int x=read();
		s[i].push_back(i-x);
	} 
	for(int i=1;i<=n;i++) {
		if(tag&&!vis[i]) dfs(i);
	}
	cout<<vec.size()<<"\n";
	for(int x:vec) printf("%d ",x);
	cout<<"\n";
	vec.clear();
}
int main() {
//	fil();
	int T=read();while(T--) work(); 
	return 0;
}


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
const int N=5e5+50,M=35*(5e5+50);
int trans[M][2],siz[M],ed[M],cnt;
void insert(int num,int x) {
	int u=0;
	for(int i=30;i>=0;i--) {
		int c=(x>>i)&1;
		if(!trans[u][c]) {
			trans[u][c]=++cnt;
		}
		u=trans[u][c];
		siz[u]++;
	}
	ed[u]=num;
}
int find_min(int u,int dep,int x) {
	//min:a_i \xor x (i \in u)
//	cout<<"find:";cout<<u<<" "<<dep<<" "<<x<<endl;
	int ans=0;
	if(dep==-1) {
		return (ed[u]^x);
	};
	for(int i=dep;~i;i--) {
		int c=(x>>i)&1; 
		if(trans[u][c]) u=trans[u][c];
		else u=trans[u][c^1],ans|=(1<<i);
	}
	return (1<<dep+1)+ans;
}
int dfs(int x,int dep,int typ) {
	if(!trans[x][1]) {
		if(trans[x][0]) return dfs(trans[x][0],dep-1,typ);
		else return 0;
	}
	if(!trans[x][0]) {
		if(siz[trans[x][1]]%2==1) {
			queue<int>q;q.push(trans[x][1]);
			int ans=2e9;
			while(!q.empty()) {
				int u=q.front();q.pop();
				if(ed[u]) {
					if(trans[x][0]) {
						if(typ==0) ans=min(ans,min(ed[u],find_min(trans[x][0],dep-1,ed[u])));
						else ans=min(ans,find_min(trans[x][0],dep-1,ed[u]));	
					}
				}
				if(trans[u][0]) q.push(trans[u][0]);
				if(trans[u][1]) q.push(trans[u][1]);
			}	
			q.push(trans[x][0]);
			while(!q.empty()) {
				int u=q.front();q.pop();
				if(ed[u]) {
					if(typ==0) ans=min(ans,(1<<dep)|ed[u]);
				}
				if(trans[u][0]) q.push(trans[u][0]);
				if(trans[u][1]) q.push(trans[u][1]);
			}	
			return ans;
		}else{
			return dfs(trans[x][1],dep-1,1);
		}
	}
	if(siz[trans[x][1]]%2==1) {
		queue<int>q;q.push(trans[x][1]);
		int ans=2e9;
		while(!q.empty()) {
			int u=q.front();q.pop();
			if(ed[u]) {
				if(trans[x][0]) {
					if(typ==0) ans=min(ans,min(ed[u],find_min(trans[x][0],dep-1,ed[u])));
					else ans=min(ans,find_min(trans[x][0],dep-1,ed[u]));	
				}
			}
			if(trans[u][0]) q.push(trans[u][0]);
			if(trans[u][1]) q.push(trans[u][1]);
		}	
		q.push(trans[x][0]);
		while(!q.empty()) {
			int u=q.front();q.pop();
//			if(ed[u]) {
//				if(typ==0) ans=min(ans,(1<<dep)|ed[u]);
//			}
			if(trans[u][0]) q.push(trans[u][0]);
			if(trans[u][1]) q.push(trans[u][1]);
		}	
		return ans;
	}else{
		if(typ==0){
			return max(dfs(trans[x][0],dep-1,typ),dfs(trans[x][1],dep-1,1)); 
		} 
		else {
			return max(dfs(trans[x][0],dep-1,1),dfs(trans[x][1],dep-1,1));
		}
	}
}
void work() {
	cnt=0;memset(ed,0,sizeof ed);memset(siz,0,sizeof siz);memset(trans,0,sizeof trans);
	int n=read();
	for(int i=1;i<=n;i++) {
		int x=read();insert(x,x);
	}
	cout<<dfs(0,30,0)<<endl;
}
#define str string
string s;
void fil(){
	freopen(((str)("5-")+s+(str)(".in")).c_str(),"r",stdin);
	freopen(((str)("5-")+s+(str)(".ans")).c_str(),"w",stdout);
}
signed main(){
	s+='1';
	for(int i=1;i<=6;i++) {
		fil();
		work();
		s.back()++;
	}
	return 0;
}


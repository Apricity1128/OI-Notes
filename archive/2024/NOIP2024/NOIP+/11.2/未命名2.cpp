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
struct node{
	int u,v,w;	
};
const int N=2e5+500;
int deg[N],f[N];
int find(int x) {
	if(f[x]==x) return f[x];
	return f[x]=find(f[x]);
}
void merge(int u,int v) {
	int x=find(u),y=find(v);
	f[x]=y;
}
set<int>s[N];
void work() {
	vector<node>ans;
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		deg[i]=0;s[i].clear();
	}
	
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].insert(v);s[v].insert(u);
		deg[u]++,deg[v]++;
	}	
	int tot=m;
	for(int i=1;i<=n;i++) {	
//		cout<<s[i].size()<<" "<<deg[i]<<"\n";
		assert(s[i].size()==deg[i]);
		if(deg[i]>=2) {
			if(deg[i]%2==1) {
				int bg=*(s[i].begin());
				vector<int>vec;
				for(int y:s[i]) vec.push_back(y);
				assert(vec.size()==deg[i]);
				for(int j=1;j+1<vec.size();j+=2) {
					int u1=vec[j],u2=vec[j+1];
					ans.push_back(node{i,u1,u2});
					s[u1].erase(i);s[u2].erase(i);
					if(s[u1].find(u2)!=s[u1].end()) {
						s[u1].erase(u2);s[u2].erase(u1);
						deg[u1]-=2,deg[u2]-=2;
						tot-=3;
					}else{
						s[u1].insert(u2);s[u2].insert(u1);
//						deg[u1]++,deg[u2]++;
						tot--;

					}
					s[i].erase(u1);s[i].erase(u2);
					deg[i]-=2;
				}
			}else {
				vector<int>vec;
				for(int y:s[i]) vec.push_back(y);
				for(int j=0;j+1<vec.size();j+=2) {
					int u1=vec[j],u2=vec[j+1];
					ans.push_back(node{i,u1,u2});
					s[u1].erase(i);s[u2].erase(i);
					if(s[u1].find(u2)!=s[u1].end()) {
						s[u1].erase(u2);s[u2].erase(u1);
						deg[u1]-=2,deg[u2]-=2;
						tot-=3;
					}else{
						s[u1].insert(u2);s[u2].insert(u1);
//						deg[u1]++;deg[u2]++;
						tot--;
					}
					s[i].erase(u1);s[i].erase(u2);
					deg[i]-=2;
				}
			}
		}
	}
	pii pi;
	if(tot==0) {
		cout<<ans.size()<<'\n';
		for(int i=0;i<ans.size();i++) {
			cout<<ans[i].u<<" "<<ans[i].v<<" "<<ans[i].w<<"\n";
		}
		return ;
	}	
	for(int i=1;i<=n;i++) {
		if(deg[i]) {
			int y=*(s[i].begin());
			pi=pii(i,y);break;
		}
	}
	for(int i=1;i<=n;i++) f[i]=i;
	for(int i=1;i<=n;i++) {
		for(int y:s[i]) {
//			cout<<y<<" -> "<<i<<"\n"; 
			merge(y,i);
		}
	}
	for(int i=1;i<=n;i++) {
		if(f[i]==i) {
			if(i==find(pi.fi)) continue;
			else {
				ans.push_back(node{pi.fi,pi.se,i});
				merge(pi.fi,i);
				pi=pii(pi.fi,i);
			}
		}
	}
	cout<<ans.size()<<'\n';
	for(int i=0;i<ans.size();i++) {
		cout<<ans[i].u<<" "<<ans[i].v<<" "<<ans[i].w<<"\n";
	}
}
signed main(){
	//fil();
	int T=read();while(T--) work();
	return 0;
}



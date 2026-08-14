#include <bits/stdc++.h>
#include "testlib.h"
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("154.in","r",stdin);
	freopen("154.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e6+605;
int n,p[N];
set<int>st;
namespace sub1{
	const int N=11;
	int purfer[N];
	vector<int>s[N];
	void build() {
		for(int i=1;i<=n;i++) s[i].clear();
		vector<int>degree(n+2,1);
		for(int i=1;i<=n-2;i++) degree[purfer[i]]++;
		set<int>leaves;
		for(int i=1;i<=n;i++) {
			if(degree[i]==1) leaves.insert(i);
		}	
		for(int i=1;i<=n-2;i++) {
			int leaf=*leaves.begin();
			//
			int v=purfer[i];
			leaves.erase(leaves.begin());
			s[v].push_back(leaf);s[leaf].push_back(v);
			if(--degree[v]==1) leaves.insert(v);
		}
		s[*leaves.begin()].push_back(n);
		s[n].push_back(*leaves.begin());
		
	}
	int cnt,_ans,ansid;
	int dep[N];
	void dfs1(int x,int fa) {
		dep[x]=dep[fa]+1;
		if(dep[x]>_ans) {
			_ans=dep[x];
			ansid=x;
			cnt=1;
		}else if(dep[x]==_ans) {
			cnt++;
		}
		for(int y:s[x]) {
			if(y==fa) continue;
			dfs1(y,x);
		}
	}
	bool check() {
		build();
		for(int i=1;i<=n;i++) {
			cnt=0,_ans=0;	
			dfs1(i,0);
//			cout<<i<<" "<<ansid<<" "<<cnt<<"\n";
			if(p[i]==-1) {
				if(cnt<=1) return 0;
			}else {
				if(cnt>1) return 0;
				if(ansid!=p[i]) return 0;
			}
		}
		return 1;
	}
	int tag;
	void dfs(int x) {
		if(tag==1) return ;
		if(x==n-2) {
			if(check()) {
				puts("Possible");
				for(int i=1;i<=n;i++) {
					for(int y:s[i]) if(i<y)cout<<i<<" "<<y<<"\n";
				}
				tag=1;
				return ;
			}else{
				return ;
			}
		}
		for(int i=1;i<=n;i++) {
			purfer[x+1]=i;
			if(tag==1) return ;
			dfs(x+1);
		}
	}
	void work() {
		dfs(0);
		if(tag==0) puts("Impossible");
		return ;
	}
}
namespace sub2{
	void work() {
		if(st.find(-1)==st.end()) {
			puts("Impossible");
			return ;
		}else{
			if(n<=3) {
				puts("Impossible");
				return ;
			}
			puts("Possible");
			for(int i=2;i<=n;i++) {
				printf("%d %d\n",1,i);
			}
			return ;
		}
	}
}
namespace sub3{
	void work() {
		int id=0;
		for(int v:st) {
			if(v!=-1) {
				id=v;
				break;
			}
		}
//		cout<<id<<endl;
		vector<int>vec1,vec2;
		for(int i=1;i<=n;i++) {
			if(i==id) continue;
			if(p[i]==-1) vec1.push_back(i);
			else vec2.push_back(i);
		}
//		cout<<st.count(-1)<<endl;
		if(vec2.size()+1<=2) {
			return puts("Impossible"),void();
		}
		if(p[id]!=-1) return puts("Impossible"),void();
		if(vec1.size()+1<=1) {
			puts("Impossible");return ;
		}else if(vec1.size()+1==2) {
			for(int i=1;i<=n;i++) {
				if(i!=id&&p[id]==-1) {
					puts("Possible");
					printf("%d %d\n",i,id);
					for(int j=1;j<=n;j++) {
						if(j!=id&&j!=i) {
							printf("%d %d\n",j,i);
						}
					}
					return ;
				}
			}
			return ;			
		}
		puts("Possible");
		int x=vec1[0],y=vec1[1];
		printf("%d %d\n",id,x);
		printf("%d %d\n",x,y);
		for(int i=2;i<vec1.size();i++) {
			printf("%d %d\n",y,vec1[i]);
		}
		int x0=vec2[0];
		printf("%d %d\n",y,x0);
		for(int i=1;i<vec2.size();i++) {
			printf("%d %d\n",x0,vec2[i]);
		}
		return ;
	}
}
namespace sub4 {
	
}
int main() {
	fil();
	n=read();
	for(int i=1;i<=n;i++) p[i]=read(),st.insert(p[i]);
	if(st.size()>=4) {
		puts("Impossible");return 0;
	}
	if(n==1) puts("Possible");
	else if(n<=9) sub1::work();
	else if(st.size()==1) sub2::work();
	else if(st.size()==2) sub3::work();
	return 0;
}


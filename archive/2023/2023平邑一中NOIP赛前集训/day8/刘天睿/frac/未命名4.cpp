#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("kitty.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
set<int>ss[N];
vector<int>s[N];
struct node{
	int id,val;
};
int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) du[i].id=i;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
		du[u].val++,du[v].val++;
	}
	for(int i=1;i<=n;i++) {
		
	}
	return 0;
}


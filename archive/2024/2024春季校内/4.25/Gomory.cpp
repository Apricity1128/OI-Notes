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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
void init() {
	for(int i=1;i<=cnt;i+=2) {
		e[i].w+=e[i^1].w,e[i^1].w=0;
	}
	return ;
}
void work() {
	for(int i=1;i<=n;i++) head[i]=now[i];
}
void dinic(int s,int t) {
	
}
void solve(int l,int r) {
	if(l==r) return ;
	S=node[l],T=node[r];	
	node[++cnt]=a[l],node[++cnt]=a[l+1];
	for(int i=l;i<=r;i++) {
		d[++node]=a[l];
		d[++cnt]=b[r]; 
	}
	solve(l,l+cnt1-1);
	solve(l+cnt1,l+cnt1+cnt2-1);
	int tmp=0;
	for(int i=l;i<=r;i++) {
		if(node[++tmp]=a[i]) return ; 
	}
	for(int i=1;i<=n;i++) {
		if 
	}
}
int main(){
	//fil();

	return 0;
}



#include<bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
int n,m;
const int N=1e3+100;
struct node{
	int v,w;
};
vector<node>s[N];
int val[N];int dp[N][N];
int main() {
	//fil();
	n=read(),m=read();
	for(int i=1;i<=n-m;i++) {
		int siz=read();
		for(int j=1;j<=siz;j++) {
			int v=read(),w=read();
			s[i].push_back(node{v,w});
			s[v].push_back(node{i,w});
		}
	}
	for(int i=n-m+1;i<=n;i++) val[i]=read();
	for(int i=1;i<=n;i++) dp[i][0]=0;
	
	return 0;
} 

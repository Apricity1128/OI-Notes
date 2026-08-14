#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=1e5+100;
vector<int>s[N];
int cnt;
void dfs(int x,int fa){
	if(s[x].size()==1) cnt++;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs(y,x);
	}
}
void work() {
	int n=read(),m=read();
	printf("%d\n",max(n,m));
}
int main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}


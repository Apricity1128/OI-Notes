#include <bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("u.in","r",stdin);
	freopen("u.out","w",stdout);
}
int d[N],n,m,vis[N];
vector<int>s[N];
void dfs(int x){
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(vis[y]) continue;
		vis[y]=1;
		dfs(y);
	}
}
int main(){
//	fil();
int t=read();
while(t--) {
	memset(d,0,sizeof d);
	m=read(),n=read();
    int u,v;
    for(int i=1;i<=n;i++){
        u=read(),v=read();
        d[u]++,d[v]++;  
        s[u].push_back(v);
        s[v].push_back(u);
    }
    memset(vis,0,sizeof vis);
    vis[1]=1;
    dfs(1);
    bool f=0;
    for(int i=1;i<=m;i++) {
    	if((vis[i]==0&&d[i]!=0)) f=1;
	}
    bool flag1=1,f2=0;
    int sum1=0,sum2=0;
    for(int i=1;i<=m;i++){
    	if(d[i]%2==1) sum1++;
    	if(d[i]%2==0) sum2++;
    }
    if((sum1==2||sum2==m)&&f==0){
    	printf("Yes\n");
	}else{
		printf("No\n");
	}
    
}
     
    return 0; 
}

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
const int N=3e5+505;
char s[N];
int ls[N],rs[N];
int ans;
void dfs(int x,int c){
	if(ls[x]==0&&rs[x]==0) {
		ans=min(ans,c);
		return ;
	}
	if(ls[x]) {
		dfs(ls[x],c+(s[x]!='L'));
	}
	if(rs[x]) {
		dfs(rs[x],c+(s[x]!='R'));
	}
} 
int main(){
	int T=read();
while(T--) {
	int n=read();
	for(int i=1;i<=n;i++) {
		ls[i]=rs[i]=s[i]=0;
	}
	ans=0x3f3f3f3f;
	scanf("%s",s+1);
	for(int i=1;i<=n;i++) {
		int u=read(),v=read();
		ls[i]=u,rs[i]=v;
	}
	dfs(1,0);
	printf("%d\n",ans);
	
}
	//fil();
	return 0;
}


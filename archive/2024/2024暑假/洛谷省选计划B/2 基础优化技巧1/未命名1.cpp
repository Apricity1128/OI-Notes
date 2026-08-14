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
int ans,n;
void dfs(int a,int b,int now){
	if(a<1||b<1||now>=ans){
		return;
	}
	if(a==1&&b==1){
		ans=now;
	}
	dfs(a-b,b,now+1);
	dfs(a,b-a,now+1);
}
int main(){
	//fil();
	int n=read();
	ans=1e9+7;
	for(int i=1;i<=n;i++) dfs(i,n,0);
	cout<<ans<<endl; 
	return 0;
}

void upd(int x,int k) {
	while(x<=n) {
		
	} 
}

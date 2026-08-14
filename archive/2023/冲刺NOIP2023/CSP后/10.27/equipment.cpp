#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("x.in","r",stdin);
	freopen("x.out","w",stdout);
}
const int N=2e5+100;
bool vis[N];
int chose[N],ans;
int a[N],b[N],c[N],res[N];
int n,m,k;
void dfs(int len,int kk) {
	if(kk>k) return ;
	if(len==m) {
		for(int i=1;i<=m;i++) {
			cout<<chose[i]<<" ";
		}
		cout<<endl;
		for(int i=1;i<=m;i++) vis[chose[i]]=0;
		int tag=0;
		for(int i=1;i<=m;i++) {
			if(!vis[chose[i]]) vis[chose[i]]=1;
			else {
				tag=1;
				break;
			}
		}
		if(tag==1) return ;
		int sum=0,x=1;
		for(int i=1;i<=m;i++) {
			x=x*n;
			sum+=c[chose[i]]*x;
		}
		if(sum>ans) {
			for(int i=1;i<=m;i++) ;
		}
		ans=max(ans,sum);
		return ;
	}
	chose[len+1]=a[len+1];
	// 
	dfs(len+1,kk);
	chose[len+1]=b[len+1];
	dfs(len+1,kk+1); 
}
void work1() {
	dfs(0,0);
	cout<<ans<<endl;
	return ;
}
int main(){
	fil();
	n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++) {
		c[i]=read();
	} 
	for(int i=1;i<=m;i++) {
		a[i]=read(),b[i]=read();
	}
	for(int i=1;i<=m;i++) {
		
	}
//	if(m<=20) work1();
	cout<<0;	
	return 0;
}


#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("si.in","r",stdin);
	freopen("si.out","w",stdout);
}
bool pan[22];
int n,m;
int a[22];
int res;
void dfs(int x,int p,int key){
	if(p>=m) return ;
	if(x==n) {
		for(int i=1;i<=n;i++) {
			if(!pan[i]) {
				if(p+a[i]<m) return ;
			}
		}
		res++;
		return ;
	}
	pan[x+1]=0;
	dfs(x+1,p,key*2);
	pan[x+1]=1;
	dfs(x+1,p+a[x+1],key*2+1);
	pan[x+1]=0;
}
signed main(){
	fil();
	n=read();
	m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	sort(a+1,a+1+n);
	dfs(0,0,0);
	cout<<res<<endl;
	
	return 0;
}


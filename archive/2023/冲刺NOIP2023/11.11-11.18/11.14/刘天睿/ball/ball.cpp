#include <bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=(c=='-'?-1:1);
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ball.in","r",stdin);
	freopen("ball.out","w",stdout);
}
const int N=100;
int s[N];
int emp[N];
int ans;
int m,n,k;
void dfs(int len){
	if(len==m) {
		for(int i=1;i<=n;i++) emp[i]=0;
		int res=0;
		for(int i=1;i<=m;i++) {
			int j=s[i];
			while(j>=1) {
				if(!emp[j]) {
					emp[j]=1;
					break;
				}else{
					j--;
				}
			}
			if(j==0) {
				res++;
			}
		}
		if(res==k) {
			ans++;
		}
		return ;
	}
	for(int i=1;i<=n;i++) {
		s[len+1]=i;
		dfs(len+1);
	}
} 
int main() {
//	fil();
	int T=read();
while(T--) {
	ans=0;
	n=read(),m=read(),k=read();
	dfs(0);
	cout<<ans<<endl;
}
	return 0;
}


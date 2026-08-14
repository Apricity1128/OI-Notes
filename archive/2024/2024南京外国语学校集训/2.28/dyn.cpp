#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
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
int n,m;
struct Mat{
	int a[2][2];
	Mat() {
		memset(a,0,sizeof a);
	}
	int * operator [] (int x) {
		return a[x];
	}
	Mat operator * (Mat b) const {
		int c[2][2];memset(c,0,sizeof c);
		for(int i=0;i<2;i++) {
			for(int j=0;j<2;j++) {
				for(int k=0;k<2;k++) {
					c[i][j]=max(c[i][j],a[i][k]+b[k][j]);
				}
			}
		}
	}
};
Mat t[N*4];
void build(int p,int l,int r) {
	if(l==r) {
		
		return ;
	}
} 
int main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u); 
	}
	return 0;
}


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
	freopen("ddtt.in","r",stdin);
	freopen("ddtt.out","w",stdout);
}
const int N=19;
int a[N][N],f[1<<N],g[1<<N][N][N][2];
void cmin(int &a,int b) {
	a=min(a,b);
}
int main(){
//	fil();
	int n=read(),res=0;
	for(int i=0;i<n;i++) 
		for(int j=0;j<n;j++) {
			a[i][j]=read();	int t;
			if(i>j&&a[i][j]!=-1) t=min(a[i][j],a[j][i]),a[i][j]-=t,a[j][i]-=t,res+=t;
		}
	int m=(1<<n)-1;
	memset(f,0x3f,sizeof f);memset(g,0x3f,sizeof g);
	f[1]=0;
	for(int s=0;s<=m;s++) {
		for(int i=0;i<n;i++) {
			if((s>>i&1)==0) continue;
			for(int j=0;j<n;j++) {
				if((s>>j&1)==0) continue;
				if(a[i][j]==-1) continue;
				cmin(f[s],g[s][i][j][0]+a[i][j]);
			}
		}
		for(int i=0;i<n;i++) {
			if((s>>i&1)==0) continue;
			for(int j=0;j<n;j++) {
				if((s>>j&1)==0) continue;
				cmin(g[s][i][j][0],f[s]);
				for(int k=0;k<n;k++) {
					if((s>>k&1)==1) continue;
					if(a[i][k]==-1) continue;
					for(int o=0;o<=1;o++) cmin(g[s|(1<<k)][k][j][i==j],g[s][i][j][o]+a[i][k]);
				}
			}
		}
	}
	if(f[m]>1e8) puts("-1");
	else cout<<f[m]+res;
	return 0;
}


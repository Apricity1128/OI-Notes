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
const int N=105;
int f[N][N];
int main() {
	int n=read();
	memset(f,0,sizeof f);
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) {
		int x=read();
		if(x==1) f[i][j]=1; 
	}
	for(int i=1;i<=n;i++) {
//		int u=read(),v=read(),w=read();
//		f[u][v]=min(f[u][v],w);
//		f[v][u]=min(f[v][u],w);
	}
	for(int k=1;k<=n;k++) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				f[i][j]=(f[i][k]&f[k][j])|f[i][j];
			}
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			printf("%d ",f[i][j]);
		}
		cout<<endl;
	}
	//fil();
	return 0;
}


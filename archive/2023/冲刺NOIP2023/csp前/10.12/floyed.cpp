#include <bits/stdc++.h>
#define ll long long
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
const int N=110;
int floyd[N][N];
int main(){
	//fil();
	int n=read(),m=read();
	memset(floyd,0x3f,sizeof floyd);
	for(int i=1;i<=n;i++) floyd[i][i]=0;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		floyd[u][v]=w;
		floyd[v][u]=w;
	}
	for(int k=1;k<=n;k++) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) floyd[i][j]=min(floyd[i][k]+floyd[k][j],floyd[i][j]);
		}
	}	
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			printf("%d ",floyd[i][j]);
		}
		printf("\n");
	}
	
	return 0;
}


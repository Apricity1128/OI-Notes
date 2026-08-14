#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
#define db double
const db eps=1e-8;
const int N=505;
db a[N][N];
int main() {
	int n=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n+1;j++) {
			scanf("%lf",&a[i][j]);
		}
	}
	for(int j=1;j<=n;j++) { //枚举列 
		int maxi=j;
		for(int i=j+1;i<=n;i++) { //找到该列最大系数 
			if(fabs(a[i][j])>fabs(a[maxi][j])) maxi=i;
		}
		for(int i=1;i<=n+1;i++) {  //移到对应行 （第j行） 
			swap(a[j][i]/**/,a[maxi][i]); 
		}
		if(fabs(a[j][j])<eps) {
			puts("No Solution");
			return 0; 
		} 
		for(int i=1;i<=n;i++) { //通过a[j][j],消其他行， 
			if(i==j) continue;
			db temp=a[i][j]/a[j][j];
			for(int k=j+1;k<=n+1;k++) {
				a[i][k]-=temp*a[j][k];
			}
		}
	}
	for(int i=1;i<=n;i++) {
		db ans=a[i][n+1]/a[i][i];
		printf("%.2lf\n",ans);
	}
	
	return 0;
}

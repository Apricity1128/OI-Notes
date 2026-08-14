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
#define db double 
const db eps=1e-8;
db a[600][600],ans[600];
void gaoxiao(int n){
	for(int j=1;j<=n;j++) {
		int maxi=j;
		for(int i=j+1;i<=n;i++) {
			if(fabs(a[i][j])>fabs(a[maxi][j])) maxi=i;
		}
		for(int k=1;k<=n+1;k++) swap(a[j][k],a[maxi][k]);
		if(fabs(a[j][j])<eps) return puts("No Solution"),void();
		for(int i=1;i<=n;i++) {
			db tmp=a[i][j]/a[j][j];
			if(i==j) continue;
			for(int k=j+1;k<=n+1;k++) {
				a[i][k]-=a[j][k]*tmp;
			}
		}		
		
	}
	for(int i=1;i<=n;i++) {
		ans[i]=a[i][n+1]/a[i][i];
		printf("%.2lf\n",ans[i]);
	}
	
	return ;
}
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n+1;j++) a[i][j]=read();
	}
	gaoxiao(n);
	return 0;
}


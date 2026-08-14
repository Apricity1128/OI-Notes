#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("gt.in","r",stdin);
	freopen("gt.out","w",stdout);
}
struct ma{
	int a[2][2];
	ma() {
		a[0][0]=a[0][1]=a[1][1]=a[1][0]=0;
	}
	int * operator [] (int x) {
		return a[x];
	}
	ma operator * (const ma b) const{
		ma c;
		for(int i=0;i<2;i++) {
			for(int j=0;j<2;j++) {
				for(int k=0;k<2;k++) {
					c[i][j]=(c[i][j]+a[i][k]*b.a[k][j]%mod1)%mod1;  //mod phi
				}
			}
		}	
		return c;
	}
}
int main() {
	//fil();
	int n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++) {
		
	}
	return 0;
}


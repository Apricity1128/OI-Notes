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
int n,m;
const int N=6e6+5;
int a[N],f[N];
int main(){
	//fil();
	n=read();
	memset(f,-1,sizeof f);
	for(int i=1;i<=n;i++) {
		a[i]=read();
		f[a[i]]=a[i];
	}
	int t=(1<<22)-1;
	for(int i=1;i<=22;i++) 
		for(int j=1;j<=t;j++) {
			if(j&(1<<(i-1))) f[j]=max(f[j],f[j^(1<<(i-1))]);
		}
	for(int i=1;i<=n;i++) printf("%d ",f[t^a[i]]);
	return 0;
}



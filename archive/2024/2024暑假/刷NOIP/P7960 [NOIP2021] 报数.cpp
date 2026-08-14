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
inline bool dig(int x) {
	while(x) {
		if(x%10==7) return 1;
		x/=10;
	}
	return 0;
}
const int M=1e7+55;
int a[M],ans[M];
int main(){
	//fil();
	int m=1e7;
	for(int i=1;i<=m;i++) {
		if(a[i]==1) continue;
		if(dig(i)) for(int j=1;j*i<=m;j++) a[i*j]=1;
	}
	int cur=1e7+1;
	for(int i=m;i>=1;i--) {
		ans[i]=cur;
		if(a[i]==0) cur=i;
	}
	int T=read(); 
	while(T--) {
		int x=read();
		if(a[x]==0) printf("%d\n",ans[x]);
		else puts("-1");
	}
	return 0;
}


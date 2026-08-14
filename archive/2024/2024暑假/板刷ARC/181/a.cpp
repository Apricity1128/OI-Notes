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
const int N=5e5+500;
int a[N],b[N];
int st[N][20];
int n;
void init(){
	int k=log2(n);
	for(int i=1;i<=n;i++) st[i][0]=a[i];
	for(int i=1;i<=k;i++) {
		for(int j=1;j+(1<<i)-1<=n;j++) {
			st[j][i]=min(st[j][i-1],st[j+(1<<(i-1))][i-1]);
		}
	}
} 
int ask(int x,int y){
	if(x>y) return n+1; 
	int k=log2(y-x+1);
	return min(st[x][k],st[y-(1<<k)+1][k]);
}
void work() {
	n=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=a[i];
	init();
	sort(b+1,b+1+n);
	int tag=1;
	for(int i=1;i<=n;i++) if(a[i]!=b[i]) tag=0;
	if(tag==1) {
		puts("0");return ;
	}
	if(a[1]==1) {
		return puts("1"),void();
	} 
	if(a[n]==1) {
		tag=1;
		if(a[1]==n) {
			puts("3");
		}else{
			puts("2");
		}
		return ;
	}
	int maxx=-1;
	for(int i=1;i<=n;i++) {
		if(a[i]==i) {
			if(maxx<i&&ask(i+1,n)>i) {
				puts("1");return ;
			}
		}
		maxx=max(maxx,a[i]);
	}
	puts("2");return ;
}
int main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}


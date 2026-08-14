#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,q,m,mm;
db f[N];
#define db double
void dfs(int x) {
	if(x==mm) {
		
	}
	for(int )
	dfs(x+1)
}
int main() {
//	fil();
	n=read(),q=read();
	m=(1<<n)-1;	mm=(1<<(n-1))-1;
	for(int i=1;i<=mm+1;i++) {
		a[i]=read();
		sum[i]=sum[i-1]+a[i];
	}
	return 0;
}


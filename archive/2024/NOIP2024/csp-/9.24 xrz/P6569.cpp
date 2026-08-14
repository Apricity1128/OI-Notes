#include <bits/stdc++.h>
#define int long long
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
	freopen("P6569_2.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int U=(1ll<<32ll)-1;
struct mat{
	int a[100][100];
	mat () {
		memset(a,0,sizeof a);
	}
	void init() {
		for(int i=0;i<100;i++) a[i][i]=U;
	}
	int * operator [] (int x) {
		return a[x];
	}
	mat operator * (mat b) {
		mat c;
		for(int k=0;k<100;k++) {
			for(int i=0;i<100;i++) {
				for(int j=0;j<100;j++) {
					c.a[i][j]^=(a[i][k]&b.a[k][j]);
				}
			}
		}
		return c;
	}
}trans,mi[333];
struct vec{
	int a[100];
	vec() {
		memset(a,0,sizeof a);
	}
	vec operator * (mat b) {
		vec c;
		for(int k=0;k<100;k++) {
			for(int j=0;j<100;j++) {
				c.a[j]^=(a[k]&b.a[k][j]);
			}
		}
		return c;
	}
}v0,v;
mat ksm(mat a,int b) {
	if(b==1) return a;
	mat s=ksm(a,b/2);s=s*s;
	if(b%2==1) s=s*a;
	return s;
}
signed main(){
//	fil();
	int n=read(),m=read(),q=read();
	for(int i=1;i<=n;i++) {
		int x=read();
		v0.a[i-1]=x;
	}
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		trans[u-1][v-1]=trans[v-1][u-1]=U;
	}
	for(int i=0;i<=31;i++) mi[i]=ksm(trans,1ll<<i);
	for(int i=1;i<=q;i++) {
		int x=read();
		v=v0;
		for(int j=31;j>=0;j--) {
			if(x>=(1ll<<j)) {
				v=v*mi[j];x-=(1ll<<j);	
			}
		}
		cout<<v.a[0]<<"\n";
	}
	return 0;
}

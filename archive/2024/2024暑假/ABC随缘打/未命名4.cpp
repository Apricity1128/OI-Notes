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
	freopen("rectangle.in","r",stdin);
	freopen("rectangle.out","w",stdout);
}
const int N=2e3+5;
int l0[N],r0[N],l1[N],r1[N];bitset<N>c[N];
int check(int i,int j) {
	return max(l0[i],l0[j])<=min(r0[i],r0[j])&&max(l1[i],l1[j])<=min(r1[i],r1[j]);
}
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		l0[i]=read(),r0[i]=read(),l1[i]=read(),r1[i]=read();
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			if(!check(i,j)) c[i][j]=1;
		}
	} 
	int sum=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<i;j++) {
			if(!check(i,j)) sum+=(c[i]&c[j]).count();
		}
	}
	cout<<sum/3<<endl;
	return 0;
}


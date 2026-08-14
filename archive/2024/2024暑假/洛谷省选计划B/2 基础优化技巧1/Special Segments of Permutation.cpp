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
const int N=2e5+500;
int _pos[N],a[N];
int cnt;
int f[N][22];
void ST(int n) {
	for(int i=1;i<=n;i++) f[i][0]=a[i];
	for(int i=1;i<=20;i++) {
		for(int j=1;j+(1<<i)-1<=n;j++) {
			f[j][i]=max(f[j][i-1],f[j+(1<<(i-1))][i-1]);
		}
	}
}
int query(int l,int r) {
	int k=log2(r-l+1);
	return max(f[l][k],f[r-(1<<k)+1][k]);
}
void solve(int l,int r) {
	if(l>=r) {
		return ;
	}
	int maxx=-1,pos;
	maxx=query(l,r);pos=_pos[maxx];
	if(r-pos+1>pos-l) {
		for(int i=l;i<=pos-1;i++) {
			int c=maxx-a[i];
			if(_pos[c]>=pos&&_pos[c]<=r) {
				cnt++;
			}
		}
	}else {
		for(int i=pos+1;i<=r;i++) {
			int c=maxx-a[i];
			if(_pos[c]<=pos&&_pos[c]>=l) {
				cnt++;
			}
		}
	}
	solve(l,pos-1);solve(pos+1,r);
}
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read(),_pos[a[i]]=i;
	ST(n);
	solve(1,n);
	cout<<cnt<<endl;
	return 0;
}


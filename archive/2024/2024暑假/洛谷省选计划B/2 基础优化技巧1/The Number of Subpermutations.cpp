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
int f[N][22],a[N],n,g[N][22];
void _ST() {
	for(int i=1;i<=n;i++) f[i][0]=a[i],g[i][0]=i;
	for(int i=1;i<=20;i++) {
		for(int j=1;j+(1<<i)-1<=n;j++) {
			if(f[j][i-1]>f[j+(1<<i-1)][i-1]) {
				g[j][i]=g[j][i-1];
			}else{
				g[j][i]=g[j+(1<<i-1)][i-1];
			}
			f[j][i]=max(f[j][i-1],f[j+(1<<i-1)][i-1]);
		}
	}
}
int query(int l,int r) {
	int k=log2(r-l+1);
	if(f[l][k]>f[r-(1<<k)+1][k]) return g[l][k];
	else return g[r-(1<<k)+1][k];
}
int cnt,pre[N];
void solve(int l,int r) {
	if(l==r) {
		if(a[l]==1) cnt++;
	}
	if(l>=r) {
		return ;
	}
	int pos=query(l,r),len=a[pos];
	if(pos-l<r-pos) {
		for(int i=l;i<=pos;i++) {
			if(i+len-1>r||i+len-1<pos) continue;
			if(pre[i+len-1]<i) {
				cnt++;
			}
		}
	}else {
		for(int i=pos;i<=r;i++) {
			if(i-len+1<l||i-len+1>pos) continue;
			if(pre[i]<i-len+1) {
				cnt++;
			}
		}
	}
	solve(l,pos-1);solve(pos+1,r);
	return ;
} 
int mp[N];
int main(){
	//fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	_ST();
	for(int i=1;i<=n;i++) {
		pre[i]=max(pre[i-1],mp[a[i]]);
		mp[a[i]]=i;
	}
	solve(1,n);
	cout<<cnt<<endl;
	return 0;
}


#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("clear.in","r",stdin);
	freopen("clear.out","w",stdout);
}
int n,m,Q;
const int N=1e5+5;
int a[N],b[N];
int solve(int l,int r) {
	b[l]=a[l];
	for(int i=l+1;i<=r;i++) {
		b[i]=a[i]-a[i-1];
	}
	int pos=l,cnt=0;
	for(int i=l;i<=r;i++) {
		while(b[i]>0&&pos-i+1<=m&&pos<=r+1) {
			if(b[pos]<0) {
				int k=min(-b[pos],b[i]);b[pos]+=k,b[i]-=k,cnt+=k;			//	cout<<k<<endl;

			}
			if(b[pos]>=0)pos++;
		}
		if(b[i]>0) b[pos]+=b[i],cnt+=b[i],b[i]=0;
	}
	return cnt;
}
signed main() {
	fil();
	n=read(),m=read(),Q=read();
	for(int i=1;i<=n;i++) a[i]=read();
	while(Q--) {
		int l=read(),r=read();printf("%lld\n",solve(l,r));//solve(l,r); 
	}
	return 0;
}


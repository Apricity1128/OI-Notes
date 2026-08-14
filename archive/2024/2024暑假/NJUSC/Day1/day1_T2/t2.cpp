#include <bits/stdc++.h>
#define int long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
void fil() {
	freopen("sample3.in","r",stdin);
	freopen("sample.out","w",stdout);
}
const int N=5e5+50;
int a[N],s[N][20],sum[N];
int ask(int l,int r) {
	int k=log2(r-l+1);
	return min(s[l][k],s[r-(1<<k)+1][k]);
}
struct node{
	int v,l,r;
};
vector<node>q;
signed main() {
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read(),s[i][0]=a[i];
	for(int i=1;i<20;i++) {
		for(int j=1;j+(1<<i)-1<=n;j++) {
			s[j][i]=min(s[j][i-1],s[j+(1<<(i-1))][i-1]);
		}
	}
	int m=read(),maxxv=0;
	if(n*m<=5e7) {
		while(m--) {
			int v=read(),l=read(),r=read();
			int sum=0;
			for(int i=l;i<=r;i++) {
				if(a[i]<=v) sum++,v-=a[i];
			}
			printf("%lld\n",sum);
		}
	}else{
		while(m--) {
			int v=read(),l=read(),r=read();
			q.push_back(node{v,l,r});
			maxxv=max(maxxv,v);
		}
	}
	if(maxxv<=30) {
		for(node tmp:q) {
			int v=tmp.v,l=tmp.l,r=tmp.r;
			int pos=l;
			int ans=0;
			while(pos<r) {
				int L=pos,R=r,res=-1;				
				while(L<=R) {
					int mid=L+R>>1;
					if(ask(pos,mid)<=v) {
						R=mid-1;
						res=mid;
					}
				}
				if(res==-1) {
					break;
				}
				if(res>r) break;
				pos=res;
				v-=a[res];
				ans++;
				if(v==0) break;
			}
			cout<<ans<<"\n";
		}
	}else{
		for(int i=1;i<=n;i++) sum[i]=sum[i-1]+a[i];
		for(node tmp:q) {
			int v=tmp.v,l=tmp.l,r=tmp.r;
			int l0=l,res=-1;
			while(l<=r) {
				int mid=l+r>>1;
				if(sum[mid]-sum[l0-1]<=v) {
					res=mid;l=mid+1;
				}else{
					r=mid-1;
				}
			}
			if(res==-1) cout<<0<<"\n";
			else cout<<res-l+1<<"\n";
		}
	}
	return 0;
}

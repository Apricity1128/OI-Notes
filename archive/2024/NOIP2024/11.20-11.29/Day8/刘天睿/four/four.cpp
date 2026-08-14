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
	freopen("four.in","r",stdin);
	freopen("four.out","w",stdout);
}
const int N=300010;
int n,a[N],dp[N],pre[N],col[N];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
int t[N*4];
void upd(int p,int l,int r,int x,int k) {
	if(l==r) {
		t[p]=k;return ;
	}
	if(x<=mid) upd(ls(p),l,mid,x,k);
	else upd(rs(p),mid+1,r,x,k);
	t[p]=max(t[ls(p)],t[rs(p)]);
}
int qry(int p,int l,int r,int nl,int nr) {
	if(nl>nr) return -1;
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	int ans=0;
	if(nl<=mid) ans=max(ans,qry(ls(p),l,mid,nl,nr));
	if(mid<nr) ans=max(ans,qry(rs(p),mid+1,r,nl,nr));
	return ans;
}
const int mod=998244353;
signed main(){
	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		if(a[i]!=a[i-1]) pre[i]=i-1;
		else pre[i]=pre[i-1];
	}
	int cnt=0,tag=n;
	for(int i=1;i<=n;i++) {
		upd(1,1,n,a[i],i);
		if(!col[a[i]]) ++cnt,col[a[i]]=1;
		if(cnt==4) {
		 for(int j=0;j<=i;j++)	dp[j]=1;
			tag=i;
			break;
		}
	}
	dp[tag]++;
	for(int i=tag+1;i<=n;i++) {
		upd(1,1,n,a[i],i);
		vector<int>c;
		int x=i;c.push_back(a[x]);
		x=pre[x];c.push_back(a[x]);
		sort(c.begin(),c.end());
		{
			int pos=0,tmp=0;
			for(int j=0;j<c.size();j++) {
				tmp=max(tmp,qry(1,1,n,pos+1,c[j]-1));
				pos=c[j];
			}
			tmp=max(qry(1,1,n,pos+1,n),tmp);
			x=tmp;
		}
		c.push_back(a[x]);
		sort(c.begin(),c.end());
		{
			int pos=0,tmp=0;
			for(int j=0;j<c.size();j++) {
				tmp=max(tmp,qry(1,1,n,pos+1,c[j]-1));
				pos=c[j];
			}
			tmp=max(qry(1,1,n,pos+1,n),tmp);
			x=tmp;
		}
		int nr=x-1;
		c.push_back(a[x]);
		//las x
		sort(c.begin(),c.end());
		{
			int pos=0,tmp=0;
			for(int j=0;j<c.size();j++) {
				tmp=max(tmp,qry(1,1,n,pos+1,c[j]-1));
				pos=c[j];
			}
			tmp=max(qry(1,1,n,pos+1,n),tmp);
			x=tmp;
		}
		int nl=x;
		if(nl==0) dp[i]=(dp[nr]);
		else dp[i]=(dp[nr]-dp[nl-1]+mod)%mod;
		dp[i]=(dp[i-1]+dp[i])%mod;
	}
	cout<<(dp[n]-dp[n-1]+mod)%mod<<"\n";
	return 0;
}

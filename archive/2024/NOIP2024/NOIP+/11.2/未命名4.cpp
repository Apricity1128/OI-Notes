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
	freopen("data.in","r",stdin);
//	freopen("data.out","w",stdout);
}
map<int,int>mp;
int n,m;
#define lowbit(x) (x&-x)
const int N=5e5+500;
int t[N],a[N],s[N];
void upd(int x,int k) {
	while(x<=m) t[x]+=k,x+=lowbit(x);
}
int qry(int x) {
	int ans=0;
	while(x) ans+=t[x],x-=lowbit(x);
	return ans; 
}

signed main(){
//	fil();
	n=read(),m=read();
	int ans=0;
	for(int i=1;i<=n;i++) a[i]=read()%m;
	for(int i=1;i<=n;i++) {
		s[i]=(s[i-1]+a[i])%m; 
//		cout<<s[i]<<"\n";
	}
	int sum=0;
	for(int r=1;r<=n;r++) {
//		cout<<r<<"\n";
//		cout<<"s:"<<s[r]<<" "<<ans<<" "<<sum<<"\n";
		ans+=(qry(m)-qry(s[r]))*m;
//		assert(ans<=1e18);
		ans+=s[r]*r-sum;
		sum+=s[r];
		if(s[r]!=0) upd(s[r],1);
	}
	cout<<ans<<"\n";

	return 0;
}



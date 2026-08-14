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
	freopen("ex_sort2.in","r",stdin);
	freopen("sort.out","w",stdout);
}
const int N=5e5+5;
int a[N],n,t[N];
#define lowbit(x) (x&-x)
void update(int x,int k) {
	while(x<=n) t[x]+=k,x+=lowbit(x);
}
int query(int l,int r) {
	int ans=0;
	while(r) ans+=t[r],r-=lowbit(r);
	l--;
	while(l) ans-=t[l],l-=lowbit(l);
	return ans;
}
void work() {
	n=read();
	for(int i=1;i<=n;i++) a[i]=read(),t[i]=0;
	int ans=0;
	for(int i=1,mx=a[1];i<=n;i++) {
		if(a[i]>mx) {
			ans++;
//			ans-=query(1,mx-1);
//			ans+=
			ans+=query(mx,mx);
			mx=a[i];
			if(query(a[i],a[i])==0) update(a[i],1);
		}else{
			if(cnt[a[i]]==1) {
				tot[a[i]]=query(a[i]+1,n);
			}
			ans+=query(a[i]+1,n);
			if(query(a[i],a[i])==0)update(a[i],1);
		}
		cout<<ans<<" ";
	} 
	cout<<"\n";
	
}
int main(){
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}


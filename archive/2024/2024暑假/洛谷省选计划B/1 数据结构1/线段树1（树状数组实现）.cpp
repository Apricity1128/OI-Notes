#include <bits/stdc++.h>
#define int long long
#define db if(0)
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
const int N=5e5+5005;
int n;
struct fenwick{
	int t[N];
	#define lowbit(x) (x&-x)
	void upd(int x,int k) {
		while(x<=n) t[x]+=k,x+=lowbit(x);
	}
	int query(int l,int r) {
		int ans=0;l--;
		while(r) ans+=t[r],r-=lowbit(r);
		while(l) ans-=t[l],l-=lowbit(l);
		return ans;
	}
}t1,t2;
int a[N];
int ask(int r) {
	return t1.query(1,r)*(r+1)-t2.query(1,r);
}
signed main(){
	//fil();
	n=read();	int q=read();

	for(int i=1;i<=n;i++) {
		a[i]=read();
		t1.upd(i,a[i]-a[i-1]);
		t2.upd(i,(a[i]-a[i-1])*i);
	}
	for(int i=1;i<=q;i++) {
		int op=read(),l=read(),r=read();
		if(op==1) {
			int k=read();
			t1.upd(l,k);t1.upd(r+1,-k);
			t2.upd(l,k*l),t2.upd(r+1,-k*(r+1));
		}else {
			printf("%lld\n",ask(r)-ask(l-1));			
		}
	} 
	return 0;;
}


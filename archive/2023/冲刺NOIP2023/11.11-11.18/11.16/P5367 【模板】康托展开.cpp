#include<bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
int n;
const int N=1e6+105,mod=998244353;
int a[N];
struct BIT{
	int tree[N];
	#define lowbit(x) (x&-x)
	void update(int x,int k) {
		while(x<=n) {
			tree[x]+=k;
			x+=lowbit(x);
		}
	}
	int query(int x){
		int ans=0;
		while(x) {
			ans+=tree[x];
			x-=lowbit(x);
		}
		return ans;
	}
}t;
int ans;
int fac[N];
int main() {
	n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	fac[0]=1;
	for(int i=1;i<=n;i++) {
		fac[i]=fac[i-1]*i%mod;
	}
	for(int i=n;i>=1;i--) {
		int x=t.query(a[i]);
		t.update(a[i],1);
		ans+=x*(fac[n-i])%mod;
		ans%=mod;
	}
	cout<<(ans+1)%mod<<endl;
	//fil();
	return 0;
}


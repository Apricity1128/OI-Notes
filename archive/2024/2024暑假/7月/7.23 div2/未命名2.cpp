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
	freopen("data.out","w",stdout);
}
const int N=2e5+5500;
int a[N];
pii b[N];
void work() {
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int sum=0,ans=0,pre=0;
	for(int i=2;i<=n;i++) {
		if(a[i]==1&&a[i-1]!=1) return puts("-1"),void();
	}
	for(int i=2;i<=n;i++) {
		if(a[i]>=a[i-1]) {
			int cnt=0;
			if(a[i-1]==1) {
				continue;
			}
			while(a[i-1]<=a[i]) {
				a[i-1]=a[i-1]*a[i-1];
				cnt++;
			}
			cnt--;
			ans+=max(0ll,pre-cnt);
			pre=max(0ll,pre-cnt);
		}
		else {
			int cnt=0;
			int tmp=a[i];
			while(a[i]<a[i-1]) {
				a[i]=a[i]*a[i];
				cnt++;
			}
			ans+=max(0ll,pre+cnt);
			pre=pre+cnt;
			a[i]=tmp;
		}
	}
	cout<<ans<<endl;
	
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}


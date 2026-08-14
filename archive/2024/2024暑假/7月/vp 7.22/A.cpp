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
const int N=5e5+50;
int a[N],cnt[N],b[N];
void work() {
	int n=read(),sum=0,res=0;
	for(int i=0;i<=n+1;i++ ) a[i]=b[i]=cnt[i]=0;
	for(int i=1;i<=n;i++) a[i]=read(),sum+=a[i];
	int pre=0;
	for(int i=1;i<=n;i++) {
		cnt[a[i]]++;
		if(cnt[a[i]]>=2) pre=max(pre,a[i]);
		b[i]=pre;sum+=b[i];
		res+=b[i];
	}
	for(int i=1;i<n;i++) {
		if(b[i]!=b[i-1]&&b[i]!=b[i+1]) res-=b[i],res+=b[i-1],b[i]=b[i-1];
	}
//	sum+=res;
	for(int i=n-1;i>0;i--) {
		if(b[i]) res-=b[i],sum+=res;
	}
	printf("%lld\n",sum);
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}


#include<bits/stdc++.h>
#define int __int128
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("Panda.in","r",stdin);
	freopen("Panda.out","w",stdout);
}
int ans,n;
int res[10000];
const int mod=1e9+7;
int ksm(int x,int y) {
	if(y==0) return 1;
	if(y==1) return x;
	int s=ksm(x,y/2);s=s*s;
	if(y%2==1) s=s*x%mod;
	return s;
//	int sum=1;
//	for(int i=1;i<=y;i++) sum*=x;return sum;
}
void dfs(int x,int sum) {
	if(sum<0) return ;
	if(ksm(2,x-1)>n) return ;
	if(sum<0) return ;
	if(sum==0) {
//		cout<<x<<" ";
		return ++ans,void();
	}
	for(int i=0;i<8;i++) {
		dfs(x+1,sum-i*ksm(2,x));
	}
}

signed main() {
//	fil();
//	for(n=1;n<=100;n++) {
//		dfs(0,n);
//		res[n]=ans;
//		ans=0;
//		cout<<n<<" "<<res[n]<<endl;
//	}	
	
	int T=read();
	while(T--) {
		int n=read();
		long long s=(((n+4)/4)*((n+6)/4))%mod;
		cout<<s<<"\n";
//		cout<<((((n+1)%mod*((n%2==1?-1:1)+n+6)+9)%mod*ksm(16,mod-2)%mod)%mod)%mod<<"\n";
	}
	return 0;
}


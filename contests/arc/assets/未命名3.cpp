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
int ans=0,mod=998244353;
signed main(){
//	fil();
int T=read();while(T--){
	int n=read(),ans=0;
	for(int i=1;i<=n;i++) {
		int x=read();ans|=x;
	}
	for(int i=1;i<n;i++) ans=ans*2%mod;
	cout<<ans%mod<<endl;
}
	
	return 0;
}


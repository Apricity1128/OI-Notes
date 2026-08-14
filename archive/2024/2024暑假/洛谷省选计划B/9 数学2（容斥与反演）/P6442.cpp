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
const int N=2e6+5,mod=1e9+7;
int a[N],s[N];
int ksm(int a,int b) {
	a=a%mod;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int sgn(int x) {
	if(x%2==1) return mod-1;
	else return 1;
}
signed main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		int k=read();
		for(int j=1;j<=k;j++) a[i]|=(1<<(read()-1));
		s[a[i]]++;
	}
	
	for(int i=0;i<m;i++) {
		for(int j=0;j<(1<<m);j++) {
			if(j&(1<<i)) s[j]+=s[j^(1<<i)];
		}		
	}
	int ans=0;
	
	for(int i=0;i<(1<<m);i++) {
//		cout<<i<<" "<<s[i]<<endl;
		ans+=sgn(m-__builtin_popcount(i))*(ksm(2,s[i])-1)%mod;
		ans%=mod;
	}
	cout<<ans;
	return 0;
}


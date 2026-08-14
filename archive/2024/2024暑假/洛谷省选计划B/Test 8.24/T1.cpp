#include <bits/stdc++.h>
#define ll long long
#define pii pair<ll,ll>
#define fi first
#define se second
using namespace std;
ll read(){
	char c=getchar();ll h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
ll P;
ll ksm(ll a,ll b) {
	if(b==0) return 1;
	a%=P;
	if(b==1) return a;
	ll s=ksm(a,b/2);s=s*s%P;
	if(b%2==1) s=s*a%P; 
	return s%P;
}
int n,m;
const ll N=3e5+500;
int f[N][205],jc[N],inv[N];
int s[205][205],ans;
signed main(){
//	fil(); 
	n=read(),m=read(),P=read();
	inv[0]=inv[1]=jc[0]=jc[1]=1;
 	for(int i=2;i<=max(n,m);i++){
 		jc[i]=1ll*jc[i-1]*i%P;
 		inv[i]=1ll*inv[P%i]*(P-P/i)%P;
	}
	s[0][0]=1;
	for(int i=1;i<=m;i++){
		for(int j=m;j>=1;j--){
			s[i][j]=(s[i-1][j-1]+1ll*s[i-1][j]*j%P)%P;
		}
		s[i][0]=0;
	}
	f[0][0]=1;
	for(int i=0;i<=n-1;i++){
		for(int j=0;j<=min(i,m);j++){
			int gl=1ll*f[i][j]*(n-i)%P*inv[n-(i-j)]%P;
			f[i+1][j]+=gl;
			f[i+1][j]%=P;
			f[i+1][j+1]+=gl;
			f[i+1][j+1]%=P;
		}
	}
	for(int i=1;i<=m;i++){
		ans=0;
		for(int j=1;j<=i;j++){
			ans+=1ll*f[n][j]*s[i][j]%P*jc[j]%P;
			ans%=P;
		}
		printf("%d\n",ans);
	}
	return 0;
}

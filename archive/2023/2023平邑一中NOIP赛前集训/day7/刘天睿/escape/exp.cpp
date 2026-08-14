#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("kitty.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
const int N=105,mod=1e9+7;

int ksm(int a,int b){
	if(a==0) return 1;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s;
} 
signed main(){
//	fil();
	int e=0,e1=5,e2=8,n=20,k=200;
	if(e==0) {
		int ans1=(ksm(e1,k)%mod-k+mod)%mod;
		int ans2=(ksm(e2,k)%mod-k+mod)%mod;
		int ans3=(ksm(n-1-e1-e2,k)%mod);
		cout<<ans1*ans2%mod*ans3%mod<<endl;
	}else{
		//case1:
		int ans1=0;
		if(e>=2) ans1=(ksm(e,k)-k+mod)%mod*(ksm(n-1-e,k)%mod)%mod;
		//case2:
		int ans2=k*(ksm(e1-e,k)-1)%mod*(ksm(e2-e,k)-1)%mod;
		cout<<(ans1+ans2)%mod<<endl;
	}
	return 0;
}


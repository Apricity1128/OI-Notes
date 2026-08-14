#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("experiment.in","r",stdin);
	freopen("experiment.out","w",stdout);
}
const int mod=1e9+7;
int ksm(int a,int b){
	if(a>mod) a=a%mod;
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s%mod; 
}
#define ny(x) (ksm(x,mod-2)%mod)
signed main(){
	fil();
	int n=read(),a=read(),b=read();
	int aa=(1-a+mod)%mod*b%mod;
	int bb=(1-b+mod)%mod*a%mod;
	int k=aa*ny(bb)%mod;
	int fm=(ksm(k,2*n)-1+mod)%mod;
	int fz=k-1; 
	int p1=fz*ny(fm)%mod;
	int res=p1;
	for(int i=2;i<=n;i++) {
		p1=p1*k%mod;
		res=(res+p1%mod)%mod;
	}
	cout<<res<<endl;
	return 0;
}



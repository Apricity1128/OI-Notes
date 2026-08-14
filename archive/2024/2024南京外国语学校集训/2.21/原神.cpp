#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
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
const int N=1e7+5;
bool p[N],isrt[N];
int prime[N],phi[N];
int n,cnt;
void init() {
	int m=5e6;
	p[1]=1;
	phi[1]=1;
	for(int i=2;i<=m;i++) {
		if(!p[i]) prime[++cnt]=i,phi[i]=i-1;
		for(int j=1;j<=cnt&&i*prime[j]<=m;j++) {
			p[i*prime[j]]=1;
			if(i%prime[j]==0) {
				phi[i*prime[j]]=phi[i]*prime[j];
				break;
			}
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
		}
	}
	isrt[2]=isrt[4]=1;
	for(int i=2;i<=cnt;i++) {
		for(int res=prime[i];res<=m;res=res*prime[i]) {
			isrt[res]=isrt[res*2]=1;		
		} 
	}
	return ;
} 
vector<int>num;
void fj(int x) {
	num.clear();
	for(int i=1;prime[i]<=x&&i<=cnt;i++) {
		if(x%prime[i]==0) {
			num.push_back(prime[i]);
		}
	}
}
int mod;
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2) s=s*a%mod;
	return s;
}
bool check(int x) {
	if(ksm(x,phi[n])!=1)  return 0;
	for(int y:num){
		if(ksm(x,phi[n]/y)==1) return 0;
	}
	return 1;
}
int d;
void work() {
	n=read();mod=n,d=read();
	if(!isrt[n]) return puts("0\n"),void();
	int r1;
	fj(phi[n]);
	for(int i=1;i<=n;i++) {
		if(check(i)) {
			r1=i;break;
		}
	}
	cout<<"r1:"<<r1<<endl;
	vector<int>ans;
//	ans.push_back(r1);
	int res=1;
//	if(res!=1)
	for(int i=1;i<=phi[n];i++) {
		res=res*r1%mod;
		if(__gcd(i,phi[n])==1) {
			ans.push_back(res);
		}
	}
	sort(ans.begin(),ans.end());
	cout<<ans.size()<<endl; 
	for(int i=0;i<ans.size();i++) {
		printf("%lld ",ans[i]);
	}
	printf("\n");
}
signed main(){
	init();
	int T=read();
	while(T--) work();
	//fil();
	return 0;
}


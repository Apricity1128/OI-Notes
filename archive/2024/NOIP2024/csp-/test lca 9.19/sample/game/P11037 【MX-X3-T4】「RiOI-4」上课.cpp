#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
const int SIZE=1<<14;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   //精髓读入
    }
    return *begin++;   //返回读入 
}
using namespace std;
#define getchar getc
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
const int mod=998244353,N=1e6+500;
int suml[N],sumr[N],sumlf[N],sumrf[N];
pii a[N];
int ksm(int a,int b) {
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
int b[N];int ans[N];
bool check(int val,int mid) {
	int sum=sumr[mid-1]+b[mid]*mid+suml[mid+1];
	if(sum>=val) return 1;
	return 0;
}
int cf[N];
signed main(){
//	fil();
	int n=read(),q=read();
	for(int i=1;i<=n;i++) {
		int l=read(),r=read();
		a[i]=pii(l,r);
		sumr[r]+=a[i].se,(sumrf[r]+=a[i].se*a[i].se%mod)%=mod;
		suml[l]+=a[i].fi,(sumlf[l]+=a[i].fi*a[i].fi%mod)%=mod;
		cf[r+1]--,cf[l]++;
	}
	for(int i=1;i<=1e6;i++) sumr[i]+=sumr[i-1],(sumrf[i]+=sumrf[i-1])%=mod;
	for(int i=1e6;i>=0;i--) suml[i]+=suml[i+1],(sumlf[i]+=sumlf[i+1])%=mod;
	for(int i=0;i<=1e6;i++) {
		b[i]=b[i-1]+cf[i];
	}
	sort(a+1,a+1+n,[](pii a,pii b){
		return a.se<b.se;
	});
	int _n=ksm(n,mod-2)%mod;
	for(int i=1;i<=q;i++) {
		int l=1,r=1e6,res;
		int x=read();
		int bar=x%mod*_n%mod;
		while(l<=r) {
			int mid=(l+r)/2;
			if(check(x,mid)) {
				res=mid;
				r=mid-1;
			} else{
				l=mid+1;
			}
		}
		int sum=sumr[res-1]+suml[res+1]+b[res]*res;
		int delta=sum-x; 
		int t=sumrf[res-1]%mod+(res-1)*(res-1)%mod*delta%mod+(res*res%mod)*(b[res]-delta)%mod+sumlf[res+1]%mod;
		t%=mod;
		long long print=(t*_n-bar*bar%mod+mod)%mod;
		printf("%lld\n",print);
	}
	return 0;
}


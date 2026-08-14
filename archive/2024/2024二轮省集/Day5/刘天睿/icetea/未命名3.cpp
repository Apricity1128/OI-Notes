#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
#define int long long
using namespace std;
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define db double

void test() {
//	db ans=1e3;
//	for(db i=0;i<=5;i+=0.01) {
//		db x=(1+i)/3;db y=(5+4+i)/3;
//		ans=min(ans,(x*x+(x-1)*(x-1)+(y-5)*(y-5)+(y-4)*(y-4)+(i-x)*(i-x)+(i-y)*(i-y)));
//		if((x*x+(x-1)*(x-1)+(y-5)*(y-5)+(y-4)*(y-4)+(i-x)*(i-x)+(i-y)*(i-y))>=6.33&&(x*x+(x-1)*(x-1)+(y-5)*(y-5)+(y-4)*(y-4)+(i-x)*(i-x)+(i-y)*(i-y))<6.34) {
//			cout<<i<<endl;
//		}
//	} 
//	cout<<ans;
//	db x=3,y=12,z=9;db maxx=1e9;
//	for(db i=3;i<=9;i+=0.01) {
//		db t=pf(x-i)+pf(y-i)+pf(z-i);
//		if(t<maxx) {
//			maxx=t;
//			cout<<i<<" ";
//			cout<<t<<endl;
//		}
}
const int N=3e5+5;
int f[N*4],sum[N];
const int mod=1000000007;
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod; 
}
int pf(int x) {
	return x*x%mod;
}
int a[N];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1) 
#define mid (l+r>>1)
int res=0;
int n,q,m,mm;
int inv[N];
inline int frac(int a,int b) {
	return a%mod*inv[b]%mod;
}
int val[N*4];
void bui(int p,int l,int r) {
	if(l==r) {
		val[p]=a[l];
		return ;
	}
	bui(ls(p),l,mid);bui(rs(p),mid+1,r);
	val[p]=val[ls(p)]+val[rs(p)];
}
void build(int p,int l,int r) {
	if(l==r) {
		f[p]=a[l];
		val[p]=a[l];
		return ;
	}
	if(p==1) f[p]=frac(val[p],r-l+1);///(r-l+1);
	else f[p]=frac(val[p]+f[p/2],r-l+2);///(r-l+2);
	build(ls(p),l,mid);
	build(rs(p),mid+1,r);
	res+=pf(f[p]-f[ls(p)]+mod)%mod+pf(f[p]-f[rs(p)]+mod)%mod;
	res%=mod;
	val[p]=(val[ls(p)]+val[rs(p)])%mod;
//	cout<<p<<" "<<f[p]<<endl;
}
//void update(int p,int l,int r,int x,int k){
//	if(l==r) {
//		f[p]=k;
//		val[p]=k;
//		return ;
//	}	
//	if(x<=mid) {
//		res-=pf(f[p]-f[ls(p)]+mod)%mod;
//		update(ls(p),l,mid);
//		res+=pf(f[p]-f[ls(p)]+mod)%mod;
//	}else{
//		res-=pf(f[p])
//	}
//	update(ls(p),l,mid);
//	update(rs(p),mid+1,r);
//	res+=pf(f[p]-f[ls(p)]+mod)%mod+pf(f[p]-f[rs(p)]+mod)%mod;
//	res%=mod;
//	cout<<p<<" "<<f[p]<<endl;
//}
void work() {
	n=read(),q=read();
	m=(1<<n)-1;
	mm=(1<<(n-1))-1; //n=3,m=7,mm=3
	inv[0]=1;
	for(int i=1;i<=m;i++) inv[i]=ksm(i,mod-2);
	if(n==2) {
		for(int i=1;i<=2;i++) a[i]=read();
		cout<<(a[1]+a[2])*inv[2]%mod<<"\n";
		for(int i=1;i<=q;i++) {
			int u=read(),v=read();
			a[u]=v;
			printf("%lld\n",(a[1]+a[2])*inv[2]%mod);
		}
		return ;
	}
	for(int i=1;i<=mm+1;i++) {
		a[i]=read();
	}
	bui(1,1,mm+1);
	build(1,1,mm+1);
	cout<<res<<endl;
	while(q--) {
		res=0;
		int x=read();
		x-=mm;
		int k=read();
		a[x]=k;
		bui(1,1,mm+1);
		build(1,1,mm+1);
		cout<<res<<"\n";
	}
}
signed main() {
//	fil();
	work();
	return 0;
}


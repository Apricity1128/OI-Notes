#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>

#include<queue>
#include<stack>
#include<map>
#include<set>
#include<deque>
#include<vector>
#include<bitset>

#include<cassert>
#include<cstdlib>
#include<complex>
#include<ctime>

#define _ putchar('\n');
#define __ putchar(' ');

#define fi first
#define se second
#define mk make_pair
#define pii pair<int,int>
#define db double
#define ll long long
#define ull unsigned long long
#define DBG printf("DBG! line:%d func:%s\n",__LINE__,__FUNCTION__);
#define CLOSE ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define infile(x)  freopen(x,"r",stdin);
#define outfile(x) freopen(x,"w",stdout);

#define cmin(i,j) (i)=min((i),(j))
#define cmax(i,j) (i)=max((i),(j))
#define f(i,j,k) for(register int i=(j),K=(k);i<=(K);i++)
#define uf(i,j,k) for(register int i=(k),J=(j);i>=(J);i--)
#define mem(t,v) memset((t),v,sizeof(t))

#define md (1000000007)
#define inf (0x3f3f3f3f)
int re(){ll x=0;bool f=0;char ch=getchar();while(ch<48||ch>57){if(ch==45)f=1;ch=getchar();}while(ch>=48&&ch<=57){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}return f?-x:x;}int nu[30];
void wr(ll x,char p=' '){register int tot=1;if(x<0)putchar('-'),x=-x;nu[1]=x%10;x=x/10;for(;x;x=x/10)nu[++tot]=x%10;for(;tot;--tot)putchar(nu[tot]+'0');putchar(p);return ;}
ll qpow(ll a,ll k) {ll s=1;for(;k;k>>=1,a=a*a%md)if(k&1)s=s*a%md;return s;}
using namespace std;
const int M=3e5,N=M+10,inv2=qpow(2,md-2),inv6=qpow(6,md-2);
int fx[]={0,1,0,-1};
int fy[]={1,0,-1,0};
ll x[N],y[N],n,m,k,t;map<pii,bool>mp;bool vis[12];
ll calc2(){
	ll res=0;
	if(n>1)(res+=(n-1)*m%md)%=md;
	if(m>1)(res+=(m-1)*n%md)%=md;
	mp.clear();
	f(i,1,t){
		f(j,0,3){
			int xx=x[i]+fx[j],yy=y[i]+fy[j];
			if(xx<1||xx>n||yy<1||yy>m)continue;
			if(!mp.count(mk(xx,yy)))((res-=1)+=md)%=md;
		}
		mp[mk(x[i],y[i])]=1;
	}
	return res;
}
bool is(int xx,int yy){return xx<1||xx>n||yy<1||yy>m;}
bool check(int xx,int yy){return ((!(xx<1||xx>n||yy<1||yy>m))&&mp.count(mk(xx,yy)))||is(xx,yy);}
ll calc3(){
	ll res=0;
	if(n>1&&m>1)(res+=(n-1)*(m-1)%md*4%md)%=md;
	if(n>2)(res+=(n-2)*m%md)%=md;
	if(m>2)(res+=(m-2)*n%md)%=md;
	mp.clear();
	f(i,1,t){
		int xx,yy;
		//---
		vis[0]=vis[1]=vis[2]=1;
		xx=x[i],yy=y[i]+1;
		if(check(xx,yy))vis[1]=vis[2]=0;
		xx=x[i],yy=y[i]-1;
		if(check(xx,yy))vis[0]=vis[1]=0;
		xx=x[i],yy=y[i]+2;
		if(check(xx,yy))vis[2]=0;
		xx=x[i],yy=y[i]-2;
		if(check(xx,yy))vis[0]=0;
		f(j,0,2)(((res-=vis[j])+=md)%=md);
		/// |
		vis[0]=vis[1]=vis[2]=1;
		xx=x[i]+1,yy=y[i];
		if(check(xx,yy))vis[1]=vis[2]=0;
		xx=x[i]-1,yy=y[i];
		if(check(xx,yy))vis[0]=vis[1]=0;
		xx=x[i]+2,yy=y[i];
		if(check(xx,yy))vis[2]=0;
		xx=x[i]-2,yy=y[i];
		if(check(xx,yy))vis[0]=0;
		f(j,0,2)(((res-=vis[j])+=md)%=md);
		//-|-
		f(i,0,11)vis[i]=1;
		xx=x[i]+1,yy=y[i]+1;
		if(check(xx,yy))vis[1]=vis[10]=0;
		xx=x[i]-1,yy=y[i]-1;
		if(check(xx,yy))vis[2]=vis[11]=0;
		xx=x[i]-1,yy=y[i]+1;
		if(check(xx,yy))vis[5]=vis[8]=0;
		xx=x[i]+1,yy=y[i]-1;
		if(check(xx,yy))vis[4]=vis[7]=0;

		xx=x[i]+1,yy=y[i];
		if(check(xx,yy))vis[0]=vis[3]=vis[7]=vis[10]=0;
		xx=x[i]-1,yy=y[i];
		if(check(xx,yy))vis[2]=vis[5]=vis[6]=vis[9]=0;
		xx=x[i],yy=y[i]-1;
		if(check(xx,yy))vis[0]=vis[4]=vis[6]=vis[11]=0;
		xx=x[i],yy=y[i]+1;
		if(check(xx,yy))vis[1]=vis[3]=vis[8]=vis[9]=0;
		f(j,0,11)(((res-=vis[j])+=md)%=md);
		
		mp[mk(x[i],y[i])]=1;
	}
	return res;
}
void solve(){
	n=re(),m=re(),k=re(),t=re();
	f(i,1,t)x[i]=re(),y[i]=re();
	if(k==2){
		if(n*m-t<=1)return wr(0,'\n');
		ll res=(n*m-t)%md*((n*m-t-1)%md)%md*inv2%md;
		wr((res-calc2()+md)%md,'\n');
	}
	else{
		// puts("nan");
		// return;
		if(n*m-t<=2)return wr(0,'\n');
		ll ans=(n*m-t)%md*((n*m-t-1)%md)%md*((n*m-t-2)%md)%md*inv6%md;
		// wr(calc2()*((n*m-t-2)%md)%md);_
		ll res=calc2()*((n*m-t-2)%md)%md-calc3();
		wr((ans-res+md)%md,'\n');
	}
}
int main(){
	infile("count.in");
	outfile("count.out");
	int t=re();
	while(t--)solve();
	return 0;
}

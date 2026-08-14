#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define inf 0x3f3f3f3f
#define fo(a,i,b) for(register ll i=a;i<=b;++i)
#define Fo(a,i,b) for(register ll i=a;i>=b;--i)
#define pr printf("\n")
#define pp printf(" ")
//#pragma GCC optimize(2)
typedef long long ll;
using namespace std;
const ll N=5e6+10;
inline void read(ll &x){ll opt=1,t=0;char ch=getchar();if(ch=='-') opt=-1,ch=getchar();while(ch<='9'&&ch>='0') t=t*10+(ch-'0'),ch=getchar();x=t;}
inline void wr(ll x){if(x<0) putchar('-'),x=-x;if(x<10) putchar(x+'0');else wr(x/10),putchar(x%10+'0');}
ll n,a[N],m,k,pre[N],pre1[N],fac[N];
//deque<ll> q;
ll q[N],front=1,rear;
inline ll qback(){return q[rear];}
inline ll qfront(){return q[front];}
inline ll qsize(){return rear-front+1;}
inline void qpush_back(ll x){q[++rear]=x;}
inline void qpop_back(){--rear;}
inline void qpop_front(){++front;}
inline void qclear(){fo(0,i,rear+1) q[i]=0;front=1;rear=0;}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	read(n);read(m);read(k);fo(1,i,n) read(a[i]);
	fo(1,i,n){
		while(qsize()&&a[qback()]<a[i]) qpop_back();
		qpush_back(i);
		while(qsize()&&i-qfront()+1>m) qpop_front();
		if(i>=m) pre[i-m+1]=a[qfront()];
	}
	qclear();
	fo(1,i,n){
		while(qsize()&&a[qback()]<a[i]) qpop_back();
		qpush_back(i);
		while(qsize()&&i-qfront()+1>m-1) qpop_front();
		if(i>=m-1&&qsize()) pre1[i-m+2]=a[qfront()];
	}
	qclear();
	Fo(n,i,1) fac[i]=fac[i+1]+pre[i];
	ll sum=0,cnt=0,maxn=fac[1]+(n>=m-1?max(pre1[1],k):0ll);
	fo(1,i,n){
		qpush_back(i);
		if(n-i+1>=m-1) cnt+=max(pre1[i],k);
		while(qsize()&&i-qfront()+1>m-1){
			sum+=pre[qfront()];
			if(n-qfront()+1>=m-1) cnt-=max(pre1[qfront()],k);
			qpop_front();
		}
		ll now=cnt+sum;
		if(n-i>=m) now+=fac[i+1]; 
		if(n-i>=m-1) now+=max(k,pre1[i+1]);
		maxn=max(maxn,now);
	}
	wr(maxn);pr;
	fclose(stdin);
	fclose(stdout);
	return 0;
}

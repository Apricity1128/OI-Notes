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
	freopen("frac.in","r",stdin);
	freopen("frac.out","w",stdout);
}
const int N=22;
int mi[N];
int gcd(int a,int b) {
	if(a<b) swap(a,b);
	if(b==0) return a;
	return gcd(b,a%b);
}
int chose[N],n,g,p,q,a,b;
int sa[N],sb[N];
bool check(int sum) {
	int x=0;
	int tot=0;
	for(int i=0;i<n;i++) {
		if(chose[i]){
			x=x+sa[i]*mi[tot++];
			
		} else{
			cct[sa[i]]++;
		}
	}
	if(x==0) return 0;
	if(x%p!=0) return false;
	__int128 c=x*q;c=c/p;
	int y=c;
	int cnt=0;
	int bb=b;
	cout<<x<<" "<<y<<endl;
	while(y) {
		cct[y]
	}
	while(bb){
		if(bb%10==y%10) bb/=10,y/=10;
		else bb/=10;
	}	
	if(y) return false;
	return true;
} 
int ansa;
int cntt[N];
int sam[N];
void dfs(int len,int sum) {
	if(len==n-1) {
		if(check(sum)) {
			int x=0,tot=0;
			for(int i=0;i<n;i++) {
				if(chose[i]) x=x+sa[i]*mi[tot++];
			}
			ansa=min(ansa,x);
		}
		return ;
	}
	chose[len+1]=1;
	dfs(len+1,sum+1);
	if(cntt[sa[len+1]]){
		chose[len+1]=0;
		dfs(len+1,sum);	
	}
	return ;
}
signed main(){
//	fil();
	mi[0]=1;
	for(int i=1;i<=18;i++) mi[i]=mi[i-1]*10;
	int T=read();
	while(T--) {
		a=read(),b=read();
		ansa=a;
		g=gcd(a,b);
		p=a/g,q=b/g;	
		n=0;
		int aa=a,bb=b;
		for(int i=0;aa;i++) {
			sa[i]=aa%10;
			aa=aa/10;
			n++;
		}		for(int i=0;i<10;i++) cntt[i]=0;

		for(int i=0;bb;i++) {
			cntt[bb%10]=1;
			bb=bb/10;
		}
		dfs(-1,0);
		__int128 c=ansa*q;c=c/p;
		int d=c;
		cout<<ansa<<" "<<d<<endl; 
	}
	return 0;
}

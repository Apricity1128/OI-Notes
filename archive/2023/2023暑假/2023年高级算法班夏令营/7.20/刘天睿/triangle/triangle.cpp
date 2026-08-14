#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+100;
int read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
int n,tot;
struct node{
	int x,y;
	double k;
	int kcnt;
}a[N];
struct BIT{
	int tree[N];
	#define lowbit(x) x&(-x)
	void update(int x,int k){
		while(x<=tot) {
			tree[x]+=k;
			x+=lowbit(x);
		}
	} 
	int query(int x) {
		int ans=0;
		while(x) {
			ans+=tree[x];
			x-=lowbit(x);
		}
		return ans;
	}
	int ask(int x,int y){
		if(y<x) return 0;
		return query(y)-query(x-1);
	}
}X,Y;
bool cmp(node a,node b){
	return a.x<b.x;
}
double b[N];
signed main(){
	n=read();
	if(n<=5000) {
		
	}
	for(int i=1;i<=n;i++) {
		a[i].x=read(),a[i].y=read();
		a[i].k= (double)a[i].x/(double)a[i].y;
		b[i]=a[i].k;
	}
	sort(a+1,a+1+n,cmp);
	sort(b+1,b+1+n);
	tot=unique(b+1,b+1+n)-(b+1);
	for(int i=1;i<=n;i++) {
		a[i].kcnt=lower_bound(b+1,b+1+tot,a[i].k)-(b);
	}
	
	int ans=0;
	for(int i=1;i<=n;i++) {
		ans=ans+abs(a[i].y*X.ask(a[i].kcnt+1,tot));
		ans=ans-abs(a[i].x*Y.ask(a[i].kcnt+1,tot));
		
		ans=ans-abs(a[i].y*X.ask(1,a[i].kcnt-1));
		ans=ans+abs(a[i].x*Y.ask(1,a[i].kcnt-1));
		X.update(a[i].kcnt,abs(a[i].x));
		Y.update(a[i].kcnt,abs(a[i].x));
	}
	cout<<ans<<endl;
	if(n<=5000){
	
	
	
	}
	return 0;
}


#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
}
int head=1,tail=0;
const int N=5e6+500;
int q[N],a[N],b[N],c[N];
signed main(){
	fil();
	int n=read(),m=read(),A=read();
	for(int i=1;i<=n;i++) a[i]=read();
	q[++tail]=0;
	a[0]=-1; 
	for(int i=1;i<=n;i++) {
		while(head<=tail&&q[head]+m<=i) head++;
		while(head<=tail&&a[q[tail]]<a[i]) tail--;
		q[++tail]=i;
		b[i]=a[q[head]];
	}
	head=tail=1;
	memset(q,0,sizeof q);
	for(int i=1;i<=n;i++) {
		while(head<=tail&&q[head]+m-1<=i) head++;
		while(head<=tail&&a[q[tail]]<a[i]) tail--;
		q[++tail]=i;
		c[i]=a[q[head]];	
	}
//	for(int i=1;i<=n;i++) {
//		cout<<b[i]<<" ";
//	}cout<<endl;
//	for(int i=1;i<=n;i++) cout<<c[i]<<" ";
	int sum=0;
	for(int i=m;i<=n;i++) sum+=b[i];
	int res=0,mx=0;
	//i=0:	
	b[m-1]=0;
	res=max(c[m-1],A)-b[m-1];
	mx=max(mx,res);
//	cout<<0<<" "<<res<<endl;
	for(int i=1;i<m-1;i++) {
		if(m-1+i<=n) res=res+(max(c[m-1+i],A)-b[m-1+i]);
		mx=max(mx,res);
	}	
	//m-1:
	if(m-1+m-1<=n) res=res+max(c[m-1+m-1],A)-b[m-1+m-1];
	res=res-(max(c[m-1],A)-b[m-1]);
	res=res+max(c[m-1],A);
	mx=max(res,mx);
	for(int i=m-1+1;i<=n;i++) {
		if(m-1+i<=n) res=res+(max(c[i+m-1],A)-b[i+m-1]);
		res=res-(max(c[i],A)-b[i]);
		res=res+(max(c[i],A));
		res=res-(max(c[i-1],A));
		mx=max(mx,res);
	}
	cout<<mx+sum<<endl;
	return 0;
}

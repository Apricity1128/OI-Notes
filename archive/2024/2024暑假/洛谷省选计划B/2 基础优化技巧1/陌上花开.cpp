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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=2e5+500;
struct node{
	int a,b,c,w,ans;
}a[N],b[N];
int Cnt[N];
int n,m;
bool cmp(node a,node b) {
	if(a.a==b.a) {
		if(a.b==b.b) {
			return a.c<b.c;
		}
		return a.b<b.b;
	}	
	return a.a<b.a;
}
bool cmp2(node a,node b) {
	if(a.b==b.b) {
		return a.c<b.c;
	}
	return a.b<b.b;
}
struct fenwick{
	int t[N];
	#define lowbit(x) (x&-x)
	void upd(int x,int k) {
		while(x<=m) t[x]+=k,x+=lowbit(x);
	}
	int qry(int x) {
		int sum=0; while(x) sum+=t[x],x-=lowbit(x);
		return sum;
	}
}t;
void cdq(int l,int r) {
	if(l==r) {
		return ;
	}
	int mid=l+r>>1;
	cdq(l,mid);cdq(mid+1,r);
	sort(b+l,b+mid+1,cmp2);sort(b+mid+1,b+r+1,cmp2);//[)
	int i=l,j=mid+1;
	for(;j<=r;j++) {
		while(b[i].b<=b[j].b&&i<=mid) {
			t.upd(b[i].c,b[i].w); 
			i++;
		} 
		b[j].ans+=t.qry(b[j].c);
	}
	for(j=l;j<i;j++) t.upd(b[j].c,-b[j].w);
	return ;
}
signed main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		a[i].a=read(),a[i].b=read(),a[i].c=read();
	}
	sort(a+1,a+1+n,cmp);
	int cnt=0;
	int sum=0;
	for(int i=1;i<=n;i++) {
		sum++;
		if((a[i].a!=a[i+1].a)||(a[i].b!=a[i+1].b)||(a[i].c!=a[i+1].c)) {
			b[++cnt]=a[i],b[cnt].w=sum,sum=0;
		}
	}
	cdq(1,cnt);
	for(int i=1;i<=cnt;i++) {
		Cnt[b[i].w+b[i].ans-1]+=b[i].w;
	}
	for(int i=0;i<n;i++) printf("%lld\n",Cnt[i]);
	return 0;
}


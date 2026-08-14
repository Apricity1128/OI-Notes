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
	freopen("pair.in","r",stdin);
	freopen("pair.out","w",stdout);
}
struct SEG{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define MID int mid=l+r>>1;
};
int n,m;int tot;
const int N=1e6+5005;
int a[N];
struct BIT{
	int t[N];
	#define lowbit(x) (x&(-x))
	void add(int x,int k) {
		while(x<=tot) {
			t[x]+=k;
			x+=lowbit(x);	
		}
	}
	int query(int l,int r) {
		l--;
		int ans1=0,ans2=0;
		while(l) {
			ans1+=t[l];
			l-=lowbit(l);	
		}
		while(r) {
			ans2+=t[r];
			r-=lowbit(r);	
		}
		return ans2-ans1;
	}
	void init() {
		memset(t,0,sizeof t);
	}
}t;
int lft[N];
void init(int q) {
	int sn=(1<<(n-q));
	int num=(1<<(q));
	for(int i=1;i<=num;i++) {
		lft[i]=(i-1)*sn+1;
	}
	lft[num+1]=tot+1;
	return ;
}
void swp(int l,int r){
	for(int i=l,j=r;i<j;i++,j--) {
		swap(a[i],a[j]);
	}
}
int calc() {
	t.init();
	int ans=0;
	for(int i=1;i<=tot;i++) {
		ans+=t.query(a[i]+1,tot);
		t.add(a[i],1);
//		cout<<i<<" "<<ans<<endl;
	}	
	return ans;	
}
void work1() {
	for(int i=1;i<=m;i++) {
		int q=read(),l=read(),r=read();
		init(q);
		for(int j=l;j<=r;j++) {
			swp(lft[j],lft[j+1]-1);
		}
		printf("%lld\n",calc());//calc();
	}
}
void work2() {
	
} 
signed main(){
	fil();
	n=read(),m=read();
	tot=(1<<n);
	for(int i=1;i<=(1<<n);i++) {
		a[i]=read();
	}
	if(n<=100) work1();
	else work2();
	return 0;
}

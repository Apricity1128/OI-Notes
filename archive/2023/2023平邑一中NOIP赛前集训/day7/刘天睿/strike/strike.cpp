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
	freopen("strike.in","r",stdin);
	freopen("strike.out","w",stdout);
}
const int N=2e5+100;
int a[N],b[N];
int n;
//t[i]:i的出现次数
//tcnt[i]: 出现次数为 i 的数的个数
//maxx: 区间众数的出现次数
struct ds{
	 int t[N],tcnt[N],maxx;
	 void add(int x) {
	 	tcnt[t[x]]--;
	 	tcnt[++t[x]]++;
	 	maxx=max(maxx,t[x]);
	 }
	 void del(int x){
	 	tcnt[t[x]]--;
	 	if(maxx==t[x]&&tcnt[t[x]]==0) maxx--;
		t[x]--; 
		tcnt[t[x]]++;
	 }
	 void init() {
	 	for(int i=0;i<=n;i++) tcnt[i]=t[i]=0; 
	 	maxx=0;
	 	return ;
	 }
}d;
void work1(){
	int ans=0;
	for(int i=1;i<=n;i++) {
		d.init();
		for(int j=i;j<=n;j++) {
			d.add(a[j]);
			if(d.maxx>(j-i+1)/2) {
				ans++;
			}
		}
	}
	cout<<ans<<endl;	
	return;
}
map<int,int>mp;
int cnt1[N];
void work2(){
	int ans=n*(n-1)/2+n;
	int sum1=0;
	for(int i=1;i<=n;i++) {
		cnt1[i]=cnt1[i-1];
		if(a[i]==1) cnt1[i]++;
		mp[2*cnt1[i-1]-i+1]++;
		sum1+=mp[2*cnt1[i]-i];
	}
	cout<<ans-sum1<<endl;
} 
struct BIT{
	int tree[N];
	#define lowbit(x) (x&-x)
	void update(int x,int k){
		while(x<=n) {
			tree[x]+=k;
			x+=lowbit(x);
		}
	}
	int query(int x) {
		while(x) {
			ans+=tree[x];
			x-=lowbit(x);
		}
		return ans;
	}
};
void work3(){
	for(int i=1;i<=n;i++) {
		
	}
} 
signed main(){
	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=a[i],c[i]=a[i];
	sort(b+1,b+1+n);sort(c+1,c+1+n);
	int tot=unique(b+1,b+1+n)-b-1;
	for(int i=1;i<=n;i++) {
		a[i]=lower_bound(b+1,b+1+tot,a[i])-b;
		cnt[a[i]]=lower_bound(c+1,c+1+n,)
	}
	if(n<=2500) work1();
	else if(tot<=2) work2();
	else{
		
	}
	return 0;
}


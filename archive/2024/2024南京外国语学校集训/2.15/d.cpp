#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("YOUngtABLEweAK.in","r",stdin);
	freopen("YOUngtABLEweAK.out","w",stdout);
}
#define ls(p) (p<<1)
#define rs(p) (p<<1|1)
#define mid (l+r>>1)
const int N=3e5+500;
int t[N*4],tag[N*4];
void push_up(int p){
	t[p]=min(t[ls(p)],t[rs(p)]);
}
void push_down(int p,int l,int r) {
	t[ls(p)]+=tag[p],t[rs(p)]+=tag[p];
	tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
	tag[p]=0;
	return ;
}
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		t[p]+=k;
		tag[p]+=k;
		return ;
	}
	push_down(p,l,r);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
}
int query(int p,int l,int r,int nl,int nr) {
	if(nr<nl) return 0;
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	push_down(p,l,r);
	int ans=1e17+7;
	if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr));
	if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr));
	return ans;
}
struct node{
	int a,b,typ,id;
}s[N];
bool cmp(node a,node b) {
	return a.b-a.a<b.b-b.a;
}
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) s[i].a=read(),s[i].id=i;
	for(int i=1;i<=n;i++) s[i].b=read();
	sort(s+1,s+1+n,cmp);
	for(int i=1;i<=n;i++) update(1,1,n,i,n,1);
	for(int i=1;i<=n;i++) {
//		cout<<s[i].id<<endl;
		update(1,1,n,s[i].id,n,-2);
		if(t[1]>=0) {
			s[i].typ=1;	
		}else{
			update(1,1,n,s[i].id,n,2);
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		ans+=s[i].typ?s[i].b:s[i].a;
	}
	cout<<ans<<endl;
	return 0;
}


#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=1e5+100;
int n,a[N],b[N];
#define lowbit(x) (x&-x)
ll read(){
	ll h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}	int rt[N];
vector<int>S[N];
struct SEG{
	struct ST{
		int ls,rs,val;
	}t[N*32];
	#define ls(x) t[x].ls
	#define rs(x) t[x].rs
	#define MID int mid=l+r>>1;
	int cnt=0;
	int modify(int p,int pre,int dep,int x){
		int p=++cnt;
		t[p]=t[pre],t[p].val++;
		if(dep==S[x].size()) {
			return p;
		}
		ls(p)=rt[S[x][dep]];
		rs(p)=modify(dep+1,x);
		return p;
	}
	int find_kth(queue<int>x,queue<int>y,int l,int r,int k){	
		int s1=0,s2=0;
		queue<int>x2,y2;
		while(!x.empty()) {
			s1+=t[ls(x.front())].val;
			x2.push(x.front());
			x.pop();
		}
		while(!y.empty()) {
			s2+=t[ls(y.front())].val;
			y2.push(y.front());
			y.pop();
		}
		int s=s2-s1;
		
		MID;
		if(l==r) {
			return l;
		}
		if(s<k) {
			while(!x2.empty()){
				x.push(rs(x2.front()));x2.pop();
			}
			while(!y2.empty()){
				y.push(rs(y2.front()));y2.pop();
			}
			return find_kth(x,y,mid+1,r,k-s);
		}else{
			while(!x2.empty()){
				x.push(ls(x2.front()));x2.pop();
			}
			while(!y2.empty()){
				y.push(ls(y2.front()));y2.pop();
			}
			return find_kth(x,y,l,mid,k);
		}
	}
	void update2(int p,int l,int r,int x,int k){
		t[p].val+=k;
		if(l==r) return ;
		MID;
		if(l<=x) update2(ls(p),l,mid,x,k);
		else update2(rs(p),mid+1,r,x,k);	
	}
	void update(int pos,int k){
		while(pos<=n) {
			update2(rt[pos],1,n,a[pos],-1);
			a[pos]=k;
			update2(rt[pos],1,n,a[pos],1);
		}
	}
	
}t;
int s[N];
void work(){
	n=read();
	struct ask{
		char opt;
		int l,r,k;
	}c[N];
	int m=read();
	for(int i=1;i<=n;i++) s[i]=read(),b[i]=s[i];
	int cnt=n;
	for(int i=1;i<=m;i++) {
		c[i].opt=getchar(),c[i].l=read(),c[i].r=read();
		if(c[i].opt=='Q') {
			c[i].k=read();
		} else{
			b[++cnt]=c[i].r;
		}
	}
	sort(b+1,b+1+cnt);
	int tot=unique(b+1,b+1+cnt)-(b+1);
	for(int i=1;i<=n;i++) {
		S[i+lowbit(i)].push_back(i);
		a[i]=lower_bound(b+1,b+1+tot,s[i])-b;
		cout<<a[i]<<" ";
//		queue<int>q;
//		int x=i;
//		while(x<=tot) {
//			x-=lowbit(x);
//			q.push(x);
//		
//		}
		for(int j=0;j<S[i].size();j++){
			t[++cnt].ls=S[i][j],t[]
		}
		rt[i]=t.modify(q,1,tot,a[i]);
	}
	cout<<endl;
	for(int i=1;i<=m;i++) {
		cout<<i<<endl;
		int l=c[i].l,r=c[i].r;
		if(c[i].opt=='Q') {
			queue<int>q1,q2;
			int x=l-1,y=r;
			while(x) {
				q1.push(rt[x]);
				x-=lowbit(x);
			}
			while(y) {
				q2.push(rt[y]);
				y-=lowbit(y);
			}
			printf("%d\n",b[t.find_kth(q1,q2,1,tot,c[i].k)]);
		}else{
			t.update(l,lower_bound(b+1,b+1+tot,r)-b);
		}
	}
}
int main(){
	work();
	return 0;
}

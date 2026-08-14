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
	freopen("history.in","r",stdin);
//	freopen("history.out","w",stdout);
}
const int N=1e5+500;
const int inf=1000000000;
struct SEG{
	struct tree{
		int cnt,val,tag;
		tree() {
			cnt=0;
			val=inf;
			tag=0;
			return ;
		}
	}t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid ((l+r)>>1) 
	void build(int p,int l,int r) {
		t[p].val=inf;
		t[p].cnt=t[p].tag=0;
		if(l==r) {
			return ;
		} ;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
	}
	tree merge(tree l,tree r) {
		tree c;
		c.val=min(l.val,r.val);
		c.cnt=0;
		if(c.val==l.val) {
			c.cnt+=l.cnt;
		}
		if(c.val==r.val) {
			c.cnt+=r.cnt;
		}
		return c;
	} 
	void push_up(int p) {
		t[p]=merge(t[ls(p)],t[rs(p)]);
		return ;
	}
	void down(int p,int k){	
		t[p].val+=k;
		t[p].tag+=k;
		return ;
	}
	void modify(int p,int l,int r,int x) {
		if(l==r) {
			t[p].cnt=1;
			t[p].val=0;
			return ;
		}
		push_down(p);
		if(x<=mid) modify(ls(p),l,mid,x);
		else modify(rs(p),mid+1,r,x);
		push_up(p);
	}
	void push_down(int p){
		if(t[p].tag==0) return ;
		t[ls(p)].val+=t[p].tag,t[ls(p)].tag+=t[p].tag,t[rs(p)].val+=t[p].tag,t[rs(p)].tag+=t[p].tag;
		t[p].tag=0;
		return ; 
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(l>r) return ;
		if(nl<=l&&r<=nr) {
			t[p].val+=k,t[p].tag+=k;
			return ;
		}
		push_down(p);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
	}
	int qmin(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) return t[p].val;
		push_down(p);
		int ans=1e9;
		if(nl<=mid) ans=min(ans,qmin(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=min(ans,qmin(rs(p),mid+1,r,nl,nr));
		return ans;
	}
	tree query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return t[p];
		}
		push_down(p);
		tree ans1;
		ans1.val=1e9;
		if(nl<=mid) ans1=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans1=merge(ans1,query(rs(p),mid+1,r,nl,nr));
		return ans1;
	}
}t;
struct QP{
	int l,r,ans,id;
}ask[N];
bool cmp(QP a,QP b){
	if(a.r==b.r) return a.l<b.l;
	return a.r<b.r;
}
int pos[N],a[N],q_ans[N];
int n,q,op;
void work1() {	
	t.build(1,1,n);
	for(int i=1;i<=n;i++) pos[a[i]]=i;
	for(int i=1;i<=q;i++) {
		int l=read(),r=read();
		ask[i]=QP{l,r,0,i};
	}
	sort(ask+1,ask+1+q,cmp);
	int p=1;
	for(int i=1;i<=n;i++) {
		int pos_pre=pos[a[i]-1],pos_nxt=pos[a[i]+1];
		vector<int>v;
		if(pos_pre>0&&pos_pre<i) {
			v.push_back(pos_pre);
		}
		if(pos_nxt>0&&pos_nxt<i){
			v.push_back(pos_nxt);
		}
		sort(v.begin(),v.end());
		if(v.size()) cout<<a[i]<<" "<<v.front()<<" "<<v.back()<<endl;
		t.modify(1,1,n,i);
		if(v.size()==1) {
			cout<<"#1 "<<i<<endl;
			t.update(1,1,n,v[0]+1,i,1);
		}else if(v.size()==2){
			cout<<"#2 "<<i<<endl;
			t.update(1,1,n,1,v[0],-1);
			t.update(1,1,n,v[1]+1,i,1);
		}else{
			cout<<"#3 "<<i<<endl;
			t.update(1,1,n,1,i,1);
		}
		for(int j=1;j<=i;j++) {
			cout<<t.qmin(1,1,n,j,j)<<" ";
		}
		sum[l]+=t.query(1,1,n,)
		cout<<"!!!";cout<<t.query(1,1,n,1,i).cnt<<endl;
		cout<<endl;
		for(int j=1;j<=m;j++)
		while(ask[p].r==i){
			for(int j=ask[p].l;j<=ask[p].r;j++) 
				q_ans[ask[p].id]+=t.query(1,1,n,ask[p].l,j).cnt;
			cout<<"?"<<ask[p].l<<" "<<ask[p].r<<" "<<q_ans[ask[p].id]<<endl;
			p++;
		}
	}
	for(int i=1;i<=q;i++) {
		printf("%lld\n",q_ans[i]);
	}
}
void work2(){
	for(int t=1;t<=q;t++) {
		int l=read(),r=read();
		for(int i=l;i<=r;i++) {
			
		}
	}
}
signed main(){
	fil();
	n=read(),op=read(),q=read();
	for(int i=1;i<=n;i++) a[i]=read();
	if(op==0) work1();
	return 0;
}


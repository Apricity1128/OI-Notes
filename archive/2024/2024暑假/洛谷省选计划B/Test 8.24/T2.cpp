#include <bits/stdc++.h>
#define ll long long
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
	freopen("feather3.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+500;
int a[N];
int n,m;
namespace sub1{
	int cnt[N];
	int query(int l,int r) {
		for(int i=l;i<=r;i++) {
			if(a[i]<=n) cnt[a[i]]++;
		}
		int sum=0,ans=-1;
		for(int i=0;i<=n;i++) {
			sum+=cnt[i];
			if(sum>=i+1) {
				ans=i;
			}
		}
		for(int i=l;i<=r;i++) cnt[a[i]]=0;
		return ans+1;
//		int res=0,mex=-1,cnt=0;
//		vector<int>vec;
//		for(int i=l;i<=r;i++) vec.push_back(a[i]);
//		sort(vec.begin(),vec.end());
//		for(int i=0;i<vec.size();i++) {
//			if(i==0&&vec[i]!=0) {
//				res-=vec[i];
//			}
//			if(i>0&&vec[i]!=vec[i-1]) {
//				int gap=vec[i]-vec[i-1];
//				res+=(cnt-1);
////				cout<<gap<<" "<<res<<endl;
//				if(res>=0) mex=max(mex,vec[i-1]+res);
//				res-=(gap-1);
//				cnt=0;
//			}
//			cnt++;
//		}
//		res+=(cnt-1);
//		if(res>=0) mex=max(mex,vec.back()+res);
//		return mex+1;
	}
	void work() {
		while(m--) {
			int l=read(),r=read();
			printf("%d\n",query(l,r));
		}
	}	
}
namespace sub2{
	struct seg{
		int cnt;
		struct tree{
			int ls,rs,val;
		}t[N*50];
		#define ls(x) (t[x].ls)
		#define rs(x) (t[x].rs)
		#define mid ((l+r)>>1)
		inline void push_up(int p){
			t[p].val=t[ls(p)].val+t[rs(p)].val;
		}
		void update(int pre,int &p,int l,int r,int x,int k) {
			if(!p) p=++cnt;
			t[p].val=t[pre].val+k;
			if(l==r) {
				return ;
			}
			if(x<=mid) rs(p)=rs(pre),update(ls(pre),ls(p),l,mid,x,k);
			else ls(p)=ls(pre),update(rs(pre),rs(p),mid+1,r,x,k);
			push_up(p);
		}
		int query(int u,int v,int l,int r,int nl,int nr) {
			if(nl<=l&&r<=nr) {
				return t[v].val-t[u].val;
			}
			int ans=0;
			if(nl<=mid) ans+=query(ls(u),ls(v),l,mid,nl,nr);
			if(mid<nr) ans+=query(rs(u),rs(v),mid+1,r,nl,nr);
			return ans;
		}
		#undef ls
		#undef rs
	}t;
	struct SEG{
		struct tree{
			int tag,val;
			tree() {
				tag=-1;
			}
		}t[N*4];
		#define ls(x) (x<<1)
		#define rs(x) (x<<1|1)
		inline void push_up(int p){
			t[p].val=t[p<<1].val+t[p<<1|1].val;
		}
		inline void push_down(int p) {
			if(t[p].tag==-1) return ;
			t[ls(p)].val=t[p].tag,t[rs(p)].val=t[p].tag;
			t[ls(p)].tag=t[p].tag,t[rs(p)].tag=t[p].tag;
			t[p].tag=-1;
		}
		void update(int p,int l,int r,int nl,int nr,int k) {
			if(nl<=l&&r<=nr) {
				t[p].tag=k;
				t[p].val=k;
				return ;
			}
			push_down(p);
			if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
			if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
			push_up(p);
		}
		int query(int p,int l,int r,int x) {
			if(l==r) {
				return t[x].val;
			}
			push_down(p);
			if(x<=mid) return query(ls(p),l,mid,x);
			else return query(rs(p),mid+1,r,x);
		}
	}T;
	int rt[N];
	int B;
	bool spec(int x) {
		return T.query(1,0,n,x);
	}
	#undef mid
	int check(int l,int r,int mid) {
		for(int i=min(n,mid+B);i>=max(0,mid-B);i--) {
			int cnt=t.query(rt[l-1],rt[r],0,n,0,i);
//			cout<<"cnt:"<<i<<" "<<cnt<<"\n";
			if(cnt>=i+1||spec(i)) {
//				cout<<"!"<<i<<endl;
				return i;
			}
		}
		return -1;
	} 
	vector<int>oversqrt;
	int query(int l,int r) {
		vector<pii>modify;
		for(int x:oversqrt) {
			int cnt=t.query(rt[l-1],rt[r],0,n,1,x);
			if(cnt>=B) {
				T.update(1,0,n,max(0,x-cnt+1),x,1);
				modify.push_back(pii(max(0,x-cnt+1),x));
			}
		}
		int L=0,R=n,res=-1;
		while(L<=R) {
			int Mid=(L+R>>1);
			int tmp=check(l,r,Mid);
			if(tmp>=0) {
				res=max(res,tmp);
				L=Mid+1;
			}else{
				R=Mid-1;
			} 
		}
		for(pii node:modify) {
			int l=node.fi,r=node.se;
			T.update(1,0,n,l,r,0);
		}
		return res+1;
	}
	int cntt[N];
	void work() {
		B=100;
		for(int i=1;i<=n;i++) {
			if(a[i]>n) {
				a[i]=-1;
			}
		}
		for(int i=1;i<=n;i++) {
			if(a[i]==-1) t.update(rt[i-1],rt[i],0,n,2,0);
			else t.update(rt[i-1],rt[i],0,n,a[i],1),cntt[a[i]]++;
		}
		for(int i=0;i<=n;i++) {
			cout<<cntt[i]<<" ";
			if(cntt[i]>=B) {
				oversqrt.push_back(i);
				cout<<"over:"<<i<<endl;
			}
		}
		for(int i=1;i<=n;i++) {
		} 
		for(int i=1;i<=m/1;i++) {
			int l=read(),r=read();
			int res=-1;
			for(int j=0;j<=n;j++) {
				if(t.query(rt[l-1],rt[r],0,n,0,j)>=j+1) {
					cout<<j<<" ";
					res=j;
				}
			}				
			cout<<"\n";

//			cout<<res+1<<"\n";
//			printf("%d\n",query(l,r));
		}
	}
}
int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	sub1::work();
//	for(int i=1;i<=n;i++) 
	return 0;
}


#include<bits/stdc++.h>
using namespace std;
namespace IO{
    char buf[1<<20],*p1,*p2;
    #define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)
    template<typename T> inline static void read(T &x){x=0;int f=1;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=(x*10)+(ch^48);ch=getchar();}if(f==-1) x=-x;}
    template<typename T,typename ...Args> inline static void read(T& x,Args& ...args){read(x);read(args...);}
    template<typename T> inline static void write(char c,T x){T p=x;if(!p) putchar('0');if(p<0){putchar('-');p=-p;}int cnt[105],tot=0;while(p){cnt[++tot]=p%10;p/=10;}for(int i=tot;i>=1;i--){putchar(cnt[i]+'0');}putchar(c);}
    template<typename T,typename ...Args> inline static void write(const char c,T x,Args ...args){write(c,x);write(c,args...);}
}using namespace IO;
#define ll long long
#define endl '\n'
#define F(i,x,y) for(int i=(x);i<=(y);++i)
#define Fo(i,x,y) for(int i=(x);i>=(y);--i)
#define fin(a) freopen(#a".in","r",stdin)
#define fout(a) freopen(#a".out","w",stdout)
const int N=5e5+10;
int n,q;
namespace sub1{
	int a[N]; 
	vector<int> Q[N];
	int x[N],y[N],sum[N];
	void solve(){
		for(int i=1,op,p,z;i<=q;++i){
			cin>>op;
			if(op==0){
				cin>>x[i]>>y[i]>>z;
				if(z==0) F(j,x[i],y[i]) a[j]=0;
				else{
					F(j,x[i],y[i]){
						if(a[j]!=0){
							a[j]=1;
							Q[j].push_back(i);
						}
					}
				}
			}
			else{
				cin>>p;
				if(a[p]==0){
					cout<<0<<endl;
					continue;
				}
				if(a[p]==-1){
					cout<<'?'<<endl;
					continue; 
				}
				for(int i=1;i<=n;++i) sum[i]=sum[i-1]+a[i];
				int flag=0;
				for(int i:Q[p]){
					if(sum[y[i]]-sum[x[i]-1]==1){
						flag=1;
						break;
					}
				}
				if(flag) cout<<1<<endl;
				else cout<<'?'<<endl;
			}
		}
	}
}
namespace sub3{
	#define ls p<<1
	#define rs p<<1|1
	struct seg{
		int sum,lazy,max,pos;
	}t[N<<2];
	int a[N],b[N];
	void pushup(int p){
		if(t[ls].max>t[rs].max) t[p]=t[ls];
		else t[p]=t[rs];
		t[p].sum=t[ls].sum+t[rs].sum;
	}
	void pushdown(int p){
		if(t[p].lazy){
			t[ls].sum=t[rs].sum=0;
			t[ls].max=t[rs].max=0;
			t[ls].lazy=t[rs].lazy=1;
			t[p].lazy=0;
		}
	}
	void build(int p,int l,int r){
		if(l==r){
			t[p].sum=a[l];
			t[p].max=a[l];
			t[p].pos=l;
			return ;
		}
		int mid=(l+r)>>1;
		build(ls,l,mid);
		build(rs,mid+1,r);
		pushup(p);
	}
	void update(int p,int pl,int pr,int l,int r){
		if(l<=pl&&pr<=r){
			t[p].lazy=1;
			t[p].sum=0;
			t[p].max=0;
			return ;
		}
		pushdown(p);
		int mid=(pl+pr)>>1;
		if(l<=mid) update(ls,pl,mid,l,r);
		if(mid+1<=r) update(rs,mid+1,pr,l,r);
		pushup(p);
	}
	int qsum(int p,int pl,int pr,int l,int r){
		if(l<=pl&&pr<=r) return t[p].sum;
		pushdown(p);
		int mid=(pl+pr)>>1,res=0;
		if(l<=mid) res+=qsum(ls,pl,mid,l,r);
		if(mid+1<=r) res+=qsum(rs,mid+1,pr,l,r);
		return res;
	}
	seg qmax(int p,int pl,int pr,int l,int r){
		if(l<=pl&&pr<=r) return t[p];
		pushdown(p);
		int mid=(pl+pr)>>1;
		seg q1={0,0,0,0},q2={0,0,0,0};
		if(l<=mid) q1=qmax(ls,pl,mid,l,r);
		if(mid+1<=r) q2=qmax(rs,mid+1,pr,l,r);
		if(q1.max>q2.max) return q1;
		else return q2;
	}
	void solve(){
		for(int i=1;i<=n;++i) a[i]=1;
		build(1,1,n);
		for(int i=1,op,x,y,z,p;i<=q;++i){
			cin>>op;
			if(op==0){
				cin>>x>>y>>z;
				if(z==0) update(1,1,n,x,y);
				else{
					if(qsum(1,1,n,x,y)==1){
						seg tmp=qmax(1,1,n,x,y);
						b[tmp.pos]=1;
					}
				}
			}
			else{
				cin>>p;
				if(b[p]==1) cout<<1<<endl;
				else{
					if(qsum(1,1,n,p,p)==0) cout<<0<<endl;
					else cout<<'?'<<endl;
				}
			}
		}
	}
}
namespace sub2{
	void solve(){
		
	}
}
signed main(){
	fin(machine);
	fout(machine);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n>>q;
	if(n<=5000) sub1::solve();
	else sub3::solve();
	return 0;
} 

/*
6 10
0 1 2 0
1 1
1 3
0 4 4 0
1 4
0 1 4 1
1 3
0 1 6 1
1 5
1 6 

499937 50
0 21229 26556 0
1 275423
0 249777 250091 0
0 344745 349838 0
0 101873 103850 0
0 442062 448012 0
1 365669
0 98900 99236 0
0 376500 384825 0
0 360595 363175 0
1 55488
0 56620 59914 0
0 335085 336378 0
1 477179
1 194309
1 432330
1 190276
0 92445 92824 0
0 438936 440333 0
0 332273 334396 0
1 98899
0 252485 252651 0
0 400480 409070 0
0 366065 367099 0
0 42794 47588 0
0 64804 65521 0
0 31387 31757 0
0 468664 469578 0
1 417955
0 366857 367086 0
1 81135
1 50143
1 319745
0 21417 27985 0
0 266755 310331 0
0 338462 338545 0
0 248460 248650 0
0 248224 249318 0
0 28145 28548 0
1 469969
0 460705 461769 0
1 139775
0 207153 209379 0
0 251126 251880 0
0 55489 56133 0
0 67139 67722 0
1 450902
0 106332 107333 0
0 351499 353064 0
1 332866

*/ 

#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fir first
#define sec second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int maxn=1e6+5,inf=0x7fffffff;
int T,n,m,q,b[maxn],f[24][maxn];
int qmax(int l, int r){
	int k=__lg(r-l+1);
	return max(f[k][l],f[k][r-(1<<k)+1]);
}
struct item{
	int ans;
	vector< pii > pre,suf;
	node(){ ans=0;}
};
item operator + (const item &a,const item &b){
	if(a.ans==0)
		return b;
	if(b.ans==0)
		return a;
	item res;
	res.ans=min(a.ans,b.ans);
	res.pre=a.pre;
	for(pii p:b.pre)
		if((res.pre.back().sec|p.sec)!=res.pre.back().sec)
			res.pre.push_back({p.fir,res.pre.back().sec|p.sec});
	res.suf=b.suf;
	for(pii p:a.suf)
		if((res.suf.back().sec|p.sec)!=res.suf.back().sec)
			res.suf.push_back({p.fir,res.suf.back().sec|p.sec});
	int j=(int)b.pre.size()-1;
	for(pii p:a.suf){
		while(j&&(p.sec|b.pre[j-1].sec)>=m)
			--j;
		if((p.sec|b.pre[j].sec)>=m)
			res.ans=min(res.ans,qmax(p.fir,b.pre[j].fir));
	}
	return res;
}
namespace SGT{
	item tree[maxn<<2];
	void build(int l,int r,int ver){
		if(l==r){
			tree[ver].ans=(b[l]>=m?f[0][l]:inf);
			tree[ver].pre=tree[ver].suf=vector<pii>(1,pii(l,b[l]));
			return ;
		}
		int mid=(l+r)>>1,lver=ver<<1,rver=ver<<1|1;
		build(l,mid,lver),build(mid+1,r,rver);
		tree[ver]=tree[lver]+tree[rver];
	}
	void modify(int l,int r,int ver,int p,int v){
		if(l==r){
			tree[ver].ans=(v>=m?f[0][l]:inf);
			tree[ver].pre=tree[ver].suf=vector<pii>(1,pii(l,v));
			return ;
		}
		int mid=(l+r)>>1,lver=ver<<1,rver=ver<<1|1;
		if(p<=mid)
			modify(l,mid,lver,p,v);
		else
			modify(mid+1,r,rver,p,v);
		tree[ver]=tree[lver]+tree[rver];
	}
	item query(int l,int r,int ver,int start,int end){
		if(start<=l&&r<=end)
			return tree[ver];
		int mid=(l+r)>>1,lver=ver<<1,rver=ver<<1|1;
		item lret,rret;
		if(end<=mid)
			return query(l,mid,lver,start,end);
		if(start>mid)
			return query(mid+1,r,rver,start,end);
		return query(l,mid,lver,start,end)+
		query(mid+1,r,rver,start,end);
	}
}
int main(){
	n=read(),q=read(),m=read();
	for(int i=1;i<=n;i++) f[0][i]=read();
	for(int i=1;i<=n;i++) b[i]=read();
	for(int j=1;j<=19;j++)
		for(int i=1;i+(1<<j)-1<=n;i++)
			f[j][i]=max(f[j-1][i],f[j-1][i+(1<<(j-1))]);
	SGT::build(1,n,1);
	while(q--){
		int op,x,y;
		if(op==1) {
			x=read(),y=read();SGT::modify(1,n,1,x,b[x]|=y);
		}
		else {
			x=read();
			int ans=SGT::tree[1].ans;
			printf("%d\n",ans==inf?-1:ans);
		}
	}
	return 0;
}

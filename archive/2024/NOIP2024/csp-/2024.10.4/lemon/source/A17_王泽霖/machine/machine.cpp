#include<bits/stdc++.h>
#define lson rt<<1
#define rson rt<<1|1
using namespace std;
struct node{
	int laz,sum0,sum1,sum2;
}tr[500005<<2];
inline int read(){
	int a=0;
	char ch=getchar();
	while(ch>'9'||ch<'0')ch=getchar();
	while('0'<=ch&&ch<='9')a=a*10+ch-48,ch=getchar();
	return a; 
}inline void pushdown(int rt,int l,int r){
	if(tr[rt].laz){
		tr[rt].laz=0;
		int mid=l+r>>1;
		tr[lson].laz=tr[rson].laz=1;
		tr[lson].sum2=tr[rson].sum2=0;
		tr[lson].sum0=mid-l+1,tr[rson].sum0=r-mid;
	}
}
void update(int rt,int l,int r,int x,int y,bool k){
	if(x<=l&&r<=y&&!k)return tr[rt].laz=1,tr[rt].sum0=r-l+1,tr[rt].sum2=0,void();
	int mid=l+r>>1;
	if(l==r&&k)return tr[rt].sum1=1,tr[rt].sum2=0,void();
	pushdown(rt,l,r);
	if(k&&x<=l&&r<=y){
		if(tr[lson].sum0==mid-l)update(lson,l,mid,x,y,k);
		else if(tr[rson].sum0==r-mid-1)update(rson,mid+1,r,x,y,k);
		return;
	}
	if(x<=mid)update(lson,l,mid,x,y,k);
	if(y>mid)update(rson,mid+1,r,x,y,k);
	tr[rt].sum0=tr[lson].sum0+tr[rson].sum0;
	tr[rt].sum1=tr[lson].sum1+tr[rson].sum1;
	tr[rt].sum2=tr[lson].sum2+tr[rson].sum2;
}int query(int rt,int l,int r,int x,int y,bool k){
	if(k&&l==r)return tr[rt].sum0?0:tr[rt].sum1?1:2;
	if(x<=l&&r<=y)return tr[rt].sum0;
	int mid=l+r>>1,ans=0;
	pushdown(rt,l,r);
	if(x<=mid)ans+=query(lson,l,mid,x,y,k);
	if(y>mid)ans+=query(rson,mid+1,r,x,y,k);
	return ans;
}void build(int rt,int l,int r){
	if(l==r)return tr[rt].sum2=1,void();
	int mid=l+r>>1;
	build(lson,l,mid),build(rson,mid+1,r);
	return tr[rt].sum2=r-l+1,void();
}struct T{
	int l,r;
}a[500005];
queue<T>q;
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	int n,m;
	n=read(),m=read();
	build(1,1,n);
	int cnt=0;
	while(m--){
		int t,l,r,x;
		t=read(),l=read();
		if(t){
			int t=query(1,1,n,l,l,1);
			putchar(!t?'0':t==2?'?':'1');
			putchar('\n');
		}else{
			r=read(),x=read();
			if(!x){
				update(1,1,n,l,r,0);
				int del=0;
				for(int j=1; j<=cnt; j++){
					T a=q.front();q.pop();
					int len=a.r-a.l+1;
					if(max(a.l,l)<=min(a.r,r)&&query(1,1,n,a.l,a.r,0)==len-1){
						update(1,1,n,a.l,a.r,1);
						del++;
						continue;
					}q.push(a);
				}cnt-=del;
			}else{
				if(query(1,1,n,l,r,0)==r-l)update(1,1,n,l,r,1);
				else{
					T tmp;tmp.l=l,tmp.r=r;
					q.push(tmp);cnt++;
				}
			}
		}
	}
	return 0;
}

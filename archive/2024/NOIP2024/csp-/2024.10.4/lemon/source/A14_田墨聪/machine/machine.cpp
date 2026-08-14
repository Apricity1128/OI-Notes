#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
using namespace std;
#define ll long long
#define il inline
#define N 500005
#define lc(x) (x<<1)
#define rc(x) (x<<1)|1
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
struct seg {
	int maxn,sum,minn,minpos;
	int l,r,tag_cover;
};
seg tr[N<<2];
il void push_up(int now) {
	tr[now].sum=tr[lc(now)].sum+tr[rc(now)].sum;
	tr[now].maxn=max(tr[lc(now)].maxn,tr[rc(now)].maxn);
	tr[now].minn=min(tr[lc(now)].minn,tr[rc(now)].minn);
	if(tr[lc(now)].minn==tr[now].minn) tr[now].minpos=tr[lc(now)].minpos;
	else tr[now].minpos=tr[rc(now)].minpos;
}
il void build(int now,int l,int r) {
	tr[now].tag_cover=-1,tr[now].l=l,tr[now].r=r;
	if(l==r) {
		tr[now].maxn=tr[now].sum=tr[now].minn=0,tr[now].minpos=l;
		return;
	}
	int mid=(l+r)>>1;
	build(lc(now),l,mid);
	build(rc(now),mid+1,r);
	push_up(now);
}
il void push_down(int now) {
	if(tr[now].tag_cover!=-1) {
		tr[lc(now)].maxn=tr[lc(now)].tag_cover=tr[now].tag_cover;
		tr[lc(now)].minn=tr[now].tag_cover;
		tr[lc(now)].sum=(tr[lc(now)].r-tr[lc(now)].l+1)*tr[now].tag_cover;
		tr[rc(now)].maxn=tr[rc(now)].tag_cover=tr[now].tag_cover;
		tr[rc(now)].minn=tr[now].tag_cover;
		tr[rc(now)].sum=(tr[rc(now)].r-tr[rc(now)].l+1)*tr[now].tag_cover;
		tr[now].tag_cover=-1;
	}
}
il void cover(int nl,int nr,int l,int r,int now,int val) {
	if(nl<=l&&r<=nr) {
		tr[now].maxn=tr[now].tag_cover=val,tr[now].sum=(r-l+1)*val;
		return;
	}
	push_down(now);
	int mid=(l+r)>>1;
	if(nl<=mid) cover(nl,nr,l,mid,lc(now),val);
	if(mid<nr) cover(nl,nr,mid+1,r,rc(now),val);
	push_up(now);
}
il int query_max(int qx,int qy,int l,int r,int now) {
	if(qx<=l&&r<=qy) return tr[now].maxn;
	push_down(now);
	int mid=(l+r)>>1,ans=-1;
	if(qx<=mid) ans=max(ans,query_max(qx,qy,l,mid,lc(now)));
	if(mid<qy) ans=max(ans,query_max(qx,qy,mid+1,r,rc(now)));
	return ans;
}
il int query_sum(int qx,int qy,int l,int r,int now) {
	if(qx<=l&&r<=qy) return tr[now].sum;
	push_down(now);
	int mid=(l+r)>>1,ans=0;
	if(qx<=mid) ans+=query_sum(qx,qy,l,mid,lc(now));
	if(mid<qy) ans+=query_sum(qx,qy,mid+1,r,rc(now));
	return ans;
}
il pair<int,int> query_min(int qx,int qy,int l,int r,int now) {
	if(qx<=l&&r<=qy) return {tr[now].minn,tr[now].minpos};
	push_down(now);
	int mid=(l+r)>>1;
	if(qy<=mid) return query_min(qx,qy,l,mid,lc(now));
	if(mid<qx) return query_min(qx,qy,mid+1,r,rc(now));
	pair<int,int> ans1=query_min(qx,qy,l,mid,lc(now)),ans2=query_min(qx,qy,mid+1,r,rc(now));
	ans1.first=min(ans1.first,ans2.first);
	if(ans1.first==ans2.first) ans1.second=ans2.second;
	return ans1;
}
int n,q;
vector<pair<int,int> > ques;
il void check(int i) {
	int l=ques[i].first,r=ques[i].second;
	int maxn=query_max(l,r,1,n,1),sum=query_sum(l,r,1,n,1);
	pair<int,int> minn=query_min(l,r,1,n,1);
	if(maxn==2) return;
	if(sum==r-l) cover(minn.second,minn.second,1,n,1,2);
}
int main() {
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	n=read(),q=read();
	build(1,1,n);
	while(q--) {
		int t=read(),l=read();
		if(!t) {
			int r=read(),p=read();
			if(p==0) {
				cover(l,r,1,n,1,1);
				//if(n<=200000) for(int i=0;i<ques.size();i++) check(i);
			}
			else ques.push_back({l,r}),check(ques.size()-1);
		}
		else {
			int ans=query_max(l,l,1,n,1)-1;
			if(ans==-1) printf("?\n");
			else printf("%d\n",ans);
		}
	}
	return 0;
}


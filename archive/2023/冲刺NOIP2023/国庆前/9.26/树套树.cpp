#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e5+5;
struct SEG{
	int v,ls,rs;
}t[N*400];
struct operation{
	bool b;
	int l,r,k;
	int pos,t;
}q[N];
int n,m,a[N],rt[N],b[N*2],len,cntt,tot,temp[3][20],cnt[3];
char opt;
#define MID int mid=l+r>>1;
int modify(int p,int l,int r,int pos,int val){
	if(!p) p=++cntt;
	t[p].v+=val;
	if(l==r) return p;
	MID;
	if(pos<=mid) t[p].ls=modify(t[p].ls,l,mid,pos,val);
	else t[p].rs=modify(t[p].rs,mid+1,r,pos,val);
	return p;
}
#define lowbit(x) (x&-x)
void prepare_modify(int x,int val){ //外层bit，内层seg 
	int k=lower_bound(b+1,b+len+1,a[x])-b;
	while(x<=n) {
		rt[x]=modify(rt[x],1,len,k,val);
		x+=lowbit(x);
	}
}
int query(int l,int r,int k) {
	if(l==r) return l;
	MID;
	int sum=0;
	for(int i=1;i<=cnt[1];i++) sum+=t[t[temp[1][i]].ls].v;
	for(int i=1;i<=cnt[2];i++) sum-=t[t[temp[2][i]].ls].v;
	if(k<=sum) {
		for(int i=1;i<=cnt[1];i++) temp[1][i]=t[temp[1][i]].ls;
		for(int i=1;i<=cnt[2];i++) temp[2][i]=t[temp[2][i]].ls;
		return query(l,mid,k);
	}else{
		for(int i=1;i<=cnt[1];i++) temp[1][i]=t[temp[1][i]].rs;
		for(int i=1;i<=cnt[2];i++) temp[2][i]=t[temp[2][i]].rs;
		return query(mid+1,r,k-sum);
	}
} 
int prepare_query(int l,int r,int k){
	memset(temp,0,sizeof temp);
	cnt[2]=cnt[1]=0;
	while(r) {
		temp[1][++cnt[1]]=rt[r];
		r-=lowbit(r);
	}
	l--;
	while(l){
		temp[2][++cnt[2]]=rt[l];
		l-=lowbit(l);
	}
	return query(1,len,k); 
}
int main(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[++len]=a[i];
	for(int i=1;i<=m;i++) {
		cin>>opt;
		q[i].b=(opt=='Q');
		if(q[i].b) q[i].l=read(),q[i].r=read(),q[i].k=read();
		else q[i].pos=read(),q[i].t=read(),b[++len]=q[i].t;
	}
	sort(b+1,b+1+len);
	len=unique(b+1,b+1+len)-(b+1);
	for(int i=1;i<=n;i++) prepare_modify(i,1);
	for(int i=1;i<=m;i++) {
		if(q[i].b) {
			printf("%d\n",b[prepare_query(q[i].l,q[i].r,q[i].k)]);
		}else{
			prepare_modify(q[i].pos,-1);
			a[q[i].pos]=q[i].t;
			prepare_modify(q[i].pos,1);
		}
	}
	return 0;
}


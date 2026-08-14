#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,y=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')y=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*y;
}
const int N=200005;
int n,q;
int a[N],val[4*N],P[4*N],sum[4*N];
void push_down(int cnt){
	if(!P[cnt])return;
	int L=cnt*2,R=cnt*2+1;
	P[L]=P[R]=1;
	val[L]=val[R]=0;
	sum[L]=sum[R]=0;
	P[cnt]=0;
	return;
}
int chg(int l,int r,int cnt,int x){
	if(l>x||r<x)return val[cnt];
	if(l==r){
		sum[cnt]=1;
		return val[cnt]=l;
	}
	push_down(cnt);
	int mid=(l+r)>>1;
	int L=chg(l,mid,cnt*2,x),R=chg(mid+1,r,cnt*2+1,x);
	if(a[L]>a[R])val[cnt]=L;
	else val[cnt]=R;
	sum[cnt]=sum[cnt*2]+sum[cnt*2+1];
	return val[cnt];
}
int zer(int l,int r,int cnt,int ll,int rr){
	if(l>rr||r<ll)return val[cnt];
	if(l>=ll&&r<=rr){
		val[cnt]=0;
		sum[cnt]=0;
		P[cnt]=1;
		return 0;
	}
	push_down(cnt);
	int mid=(l+r)>>1,ans;
	int L=zer(l,mid,cnt*2,ll,rr),R=zer(mid+1,r,cnt*2+1,ll,rr);
	if(a[L]>a[R])val[cnt]=L;
	else val[cnt]=R;
	sum[cnt]=sum[cnt*2]+sum[cnt*2+1];
	return val[cnt];
}
int src(int l,int r,int cnt,int ll,int rr){
	if(l>rr||r<ll)return 0;
	if(l>=ll&&r<=rr)return val[cnt];
	push_down(cnt);
	int mid=(l+r)>>1,ans;
	int L=src(l,mid,cnt*2,ll,rr),R=src(mid+1,r,cnt*2+1,ll,rr);
	if(a[L]>a[R])ans=L;
	else ans=R;
	return ans;
}
int find(int l,int r,int cnt,int x){
	if(l==r)return l;
	push_down(cnt);
	int mid=(l+r)>>1;
	if(sum[cnt*2]>=x)return find(l,mid,cnt*2,x);
	else return find(mid+1,r,cnt*2+1,x-sum[cnt*2]);
}
signed main(){
	freopen("delet.in","r",stdin);
	freopen("delet.out","w",stdout);
	n=read(),q=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++)chg(1,n,1,i);
	while(q--){
		int l=read(),r=read();
		l=find(1,n,1,l);
		r=find(1,n,1,r);
		int x=src(1,n,1,l,r);
		zer(1,n,1,l,r);
		chg(1,n,1,x);
	}
	for(int i=1;i<=n;i++){
		if(src(1,n,1,i,i))printf("%d ",a[i]);
	}puts("");
	return 0;
}
/*
7 4
48 1 57 25 69 26 88
1 2
2 3
2 5
1 2
*/

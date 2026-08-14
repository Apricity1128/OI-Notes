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
const int N=13000003;
int n,q;
int L[N],R[N],sum[N];
int tot,prm[1000003];
bool vis[10000003];
map<int,int> mp;
void init(){
	for(int i=2;i<=10000000;i++){
		if(!vis[i]){
			tot++;
			prm[tot]=i;
			mp[i]=tot;
		}
		for(int j=1;prm[j]*i<=10000000&&j<=tot;j++){
			vis[prm[j]*i]=1;
			if(i%prm[j]==0)break;
		}
	}
	return;
}
const int M=200005;
int a[M],pre_one[M],pre_prm[M];
int frt[M],num;
void add(int l,int r,int cnt,int frm,int x){
	if(l==r){
		sum[cnt]=sum[frm]+1;
		return;
	}
	int mid=(l+r)>>1;
	if(x>=l&&x<=mid){
		R[cnt]=R[frm];
		L[cnt]=++num;
		add(l,mid,L[cnt],L[frm],x);
		sum[cnt]=sum[L[cnt]]+sum[R[cnt]];
		return;
	}
	if(x>=mid+1&&x<=r){
		L[cnt]=L[frm];
		R[cnt]=++num;
		add(mid+1,r,R[cnt],R[frm],x);
		sum[cnt]=sum[L[cnt]]+sum[R[cnt]];
		return;
	}
	return;
}
int find(int l,int r,int cnt,int x){
	if(l==r)return sum[cnt];
	int mid=(l+r)>>1;
	if(x>=l&&x<=mid)return find(l,mid,L[cnt],x);
	if(x>=mid+1&&x<=r)return find(mid+1,r,R[cnt],x);
	return 0;
}
int src(int l,int r,int ll,int rr,int nd){
	if(l==r)return l;
	int mid=(l+r)>>1;
	if(sum[L[rr]]-sum[L[ll]]>=nd)return src(l,mid,L[ll],L[rr],nd);
	else return src(mid+1,r,R[ll],R[rr],nd-(sum[L[rr]]-sum[L[ll]]));
}
signed main(){
	freopen("destroy.in","r",stdin);
	freopen("destroy.out","w",stdout);
	init();
	tot++;
	n=read(),q=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++){
		if(a[i]==1){
			pre_one[i]++;
			continue;
		}
		if(vis[a[i]]==0)pre_prm[i]++;
		else {
			for(int j=1;prm[j]*prm[j]<=a[i];j++)if(a[i]%prm[j]==0){
				while(a[i]%prm[j]==0)a[i]/=prm[j];
				if(a[i]==1)pre_prm[i]++,a[i]=prm[j];
				else a[i]=0;
				break;
			}
		}
	}
	for(int i=1;i<=n;i++)pre_one[i]+=pre_one[i-1],pre_prm[i]+=pre_prm[i-1];
	for(int i=1;i<=n;i++){
		if(a[i]==1||a[i]==0){
			frt[i]=frt[i-1];
			continue;
		}
		frt[i]=++num;
		add(1,tot,frt[i],frt[i-1],mp[a[i]]);
	}
	while(q--){
		int l=read(),r=read();
		int x=pre_prm[r]-pre_prm[l-1],y=pre_one[r]-pre_one[l-1],z=r-l+1;
		if(x==0){
			if(y==z){
				puts("-1");
				continue;
			}
			else printf("%d\n",y);
		}
		else{
			int maxn=src(1,tot,frt[l-1],frt[r],(x+2)/2);
			int sm=find(1,tot,frt[r],maxn)-find(1,tot,frt[l-1],maxn);
			if(sm==z-y){
				puts("-1");
				continue;
			}
			else printf("%d\n",max((x+1)/2,sm)+y);
		}
	}
	return 0;
}

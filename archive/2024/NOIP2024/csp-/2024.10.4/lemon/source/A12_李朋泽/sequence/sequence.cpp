#include<iostream>
#include<cstdio>
#include<cmath>
#include<map>
#include<cstring>
#define ll long long 
#define re register 
using namespace std;
const ll inf=0x3f3f3f3f3f3f3f3f;
int n;
map<ll,int> ma;
int cnt=0;
ll a[2000005];
ll fa[2000005][25],fi[2000005][25];
ll ans=0; 
ll  pos[2000005];
bool f=1;
ll qa(int l,int r){
	int k=log2(r-l+1);
	return max(fa[l][k],fa[r-(1<<k)+1][k]);
}
ll qi(int l,int r){
	int k=log2(r-l+1);
	return min(fi[l][k],fi[r-(1<<k)+1][k]);
}
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	scanf("%d",&n);
	for(re int i=1;i<=n;++i){
		scanf("%lld",&a[i]);
		if(a[i]<a[i-1]) f=0;
	}
 if(n*n<=10000000){
   		for(re int i=1;i<=n;++i){
		re ll maxx=-inf,minn=inf;
		for(re int j=i;j<=n;++j){
			maxx=max(maxx,a[j]);
			minn=min(minn,a[j]);
		   ans=max(ans,maxx-minn-j+i-1);	
		}
	}
	printf("%lld\n",ans);
 }
   else if(f){
   	ll maxx=0;
   	for(re int i=1;i<=n;++i){
   		ans=max(ans,a[i]-i-1+maxx);
   		maxx=max(maxx,-a[i]+i);
	   }
	   printf("%lld\n",ans);
   }
   else {
   	for(re int i=1;i<=n;++i){
   		if(ma.find(a[i])==ma.end()) ma[a[i]]=++cnt;
	   }
	   	int h=log2(n)+1;
   	for(re int i=1;i<=n;++i){
   		fa[i][0]=fi[i][0]=a[i];
	   }
	for(re int i=1;i<=h;++i){
		for(re int j=1;j+(1<<i)-1<=n;++j){
		fa[j][i]=max(fa[j][i-1],fa[j+(1<<(i-1))][i-1]);
		fi[j][i]=min(fi[j][i-1],fi[j+(1<<(i-1))][i-1]);
		}
	}
	memset(pos,0x3f,sizeof pos);
	for(re int i=1;i<=n;++i){
		for(map<ll,int>::iterator it=ma.begin();it!=ma.end();++it){
			ll  sj=(*it).first;
			ll nj=(*it).second;
			if(sj>a[i]) continue;
			if(pos[nj]==inf) continue;
			if(qa(pos[nj],i)!=a[i]||qi(pos[nj],i)!=sj) continue;
			ans=max(ans,a[i]-sj-(i-pos[nj]+1));
		}
		pos[ma[a[i]]]=i;
	}
	memset(pos,0x3f,sizeof pos);
	for(re int i=n;i>=1;--i){
		for(map<ll,int>::iterator it=ma.begin();it!=ma.end();++it){
			ll  sj=(*it).first;
			ll nj=(*it).second;
				if(sj>a[i]) continue;
			if(pos[nj]==inf) continue;
			if(qa(i,pos[nj])!=a[i]||qi(i,pos[nj])!=sj) continue;
			ans=max(ans,a[i]-sj-(pos[nj]-i+1));
		}
		pos[ma[a[i]]]=i;
	}
	printf("%lld\n",ans);
 }
	return 0;
}
/*
6
1 5 8 99 44 55

ans:94
*/

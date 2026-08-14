#include<bits/stdc++.h>//
using namespace std;
const int N=1e7+5;
#define ll long long
ll n,m,k;
ll a[N];
ll mx[N],mx2[N];
ll ka[N],p1[N],p2[N];
ll sum[N],ff[N],p[N];
struct node{
	ll id,w;
}q[N];
ll h,t;
ll read(){
	ll x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		c=getchar();
	} 
	while(c>='0'&&c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*f;
}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	scanf("%lld%lld%lld",&n,&m,&k);
	for(int i=1;i<=n;i++){
		a[i]=read();
	}
//	t=1,h=0;
	for(int i=n;i>=1;i--){
		while(h>=t+1&&q[t].id-i+1>m){
			t++;
		}
	//	cout<<"ll "<<q[h].w<<" "<<a[i]<<endl;
	//		cout<<"th"<<" "<<t<<" "<<h<<endl;
		ll hh=0;
		while(h-1>=t&&q[h].w<a[i]){
			hh=max(hh,q[h].w);	
			h--;
	//		cout<<"th"<<" "<<t<<" "<<h<<endl;
		}
		q[++h].w=a[i];
		q[h].id=i;
		mx[i]=q[t+1].w;
		if(t+2>h){
			mx2[i]=hh;
		}else{
			mx2[i]=q[min(t+2,h)].w;
		}
		if(q[t+1].id-i+1==m){
			ka[i]=1;
			ff[i]=max(mx2[i],k);	
			p[i]=max(mx2[i],k);
		} else{
			ff[i]=max(k,mx[i]);
			p[i]=max(mx[i],k);
		}
	/*	for(int j=t;j<=h;j++){
			cout<<q[j].id<<" "<<q[j].w<<endl;
		}
		cout<<endl;*/
	}
/*	for(int i=1;i<=n;i++){
		cout<<mx[i]<<" "<<mx2[i]<<endl;
	}*/
	for(int i=1;i<=n;i++){
		ka[i]+=ka[i-1];
		sum[i]=mx[i];
	}
	for(int i=1;i<=n;i++){
	//	cout<<ff[i]<<" ";
		sum[i]+=sum[i-1];
		ff[i]+=ff[i-1];
	}
//	cout<<endl;
	ll anss=0,ans=0;
	anss=sum[n-m+1];
	for(int i=1;i<=n+1;i++){
		ll s1=0,s2=0;
		s1=sum[i-1]-sum[i-m];
		s2=p[i]+ff[i-1]-ff[i-m];
	//	cout<<i<<" "<<s1<<" "<<s2<<endl;
		ans=max(ans,anss-s1+s2);
	}
	printf("%lld\n",ans);
	return 0;
}

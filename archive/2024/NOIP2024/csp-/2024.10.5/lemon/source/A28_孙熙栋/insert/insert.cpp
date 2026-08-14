#include<bits/stdc++.h>
#define rd read()
#define ll long long
#define for_(a,b,c) for(int a=b;a<=c;++a)
using namespace std;
	ll n,m,A;
	const int N=5e6+10;
	ll a[N];
	ll f[N],g[N];
	int s[N],h,t;
	ll ff[N],gg[N];
	ll sff[N],sgg[N];
	ll b[N];
	inline ll read(){ll d=0,f=0;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-')f=1;ch=getchar();}while(ch<='9'&&ch>='0'){d=(d<<1)+(d<<3)+ch-'0';ch=getchar();}return f?-d:d;}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	/*
	3 2 50
	60 100 70  
	*/
	/*
	10 9 36
	48 99 14 39 73 45 71 11 46 96
	*/
	n=rd,m=rd,A=rd;
	for_(i,1,n)a[i]=rd;
	if(n<=5000){
		ll ans=0;
		for_(i,1,n+1){
			for_(j,1,n+1){
				if(j<i)b[j]=a[j];
				if(j==i)b[j]=A;
				if(j>i)b[j]=a[j-1];
			}
			h=1,t=1;
			s[1]=0;
			ll res=0;
			for_(j,1,n+1){
				while(b[j]>b[s[t]]&&h<t)--t;
				s[++t]=j;
				while(j-s[h]+1>m&&h<t)++h;
				if(j>=m)res+=b[s[h]];
			}
			ans=max(ans,res);
//			for_(j,1,n+1)cout<<b[j]<<" ";
//			cout<<endl<<res<<endl;
		}
		cout<<ans<<endl;
		return 0;
	}
	h=1,t=1;
	s[1]=0;
	for_(i,1,n){
		while(a[i]>a[s[t]]&&h<t)--t;
		s[++t]=i;
		while(i-s[h]+1>m&&h<t)++h;
		if(i>=m)f[i]=f[i-1]+a[s[h]];
	}
	h=1,t=1;
	s[1]=n+1;
	for(int i=n;i>=1;--i){
		while(a[i]>a[s[t]]&&h<t)--t;
		s[++t]=i;
		while(s[h]-i+1>m&&h<t)++h;
		if(n-i+1>=m)g[i]=g[i+1]+a[s[h]];
	}
	h=1,t=1;
	s[1]=0;
	for_(i,1,n){
		while(a[i]>a[s[t]]&&h<t)--t;
		s[++t]=i;
		while(i-s[h]+1>m-1&&h<t)++h;
		if(i>=m-1)ff[i]=max(A,a[s[h]]);
	}
	for_(i,1,n)sff[i]=sff[i-1]+ff[i];
//	h=1,t=1;
//	s[1]=n+1;
//	for(int i=n+1;i>=1;--i){
//		while(a[i]>a[s[t]]&&h<t)--t;
//		s[++t]=i;
//		while(s[h]-i+1>m-1&&h<t)++h;
//		if(n-i+1>=m-1)gg[i]=max(A,a[s[h]]);
//	}
//	for(int i=n;i>=1;--i)sgg[i]=sgg[i+1]+gg[i];
	ll ans=0;
	for_(i,1,n+1){
		ans=max(ans,f[i-1]+g[i]+sff[min(n,i+m-2)]-sff[max(0,i-2)]);
	}
//	ans=max(ans,f[n]+max(A,ff[n]));
//	ans=max(ans,g[1]+max(A,gg[1]));
	cout<<ans;
	
	
	//302303511919358

	return 0;
}

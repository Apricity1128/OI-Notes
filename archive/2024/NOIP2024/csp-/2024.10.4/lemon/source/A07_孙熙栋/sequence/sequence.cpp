#include<bits/stdc++.h>
#define ll long long
#define rd read()
#define for_(a,b,c) for(int a=b;a<=c;++a)
using namespace std;
	int n,H,Max;
	const int N=2e6+10;
	int a[N];
	int f[N][30],g[N][30];
	ll Qmax(int l,int r){
		int S=log2(r-l+1);
		return max(f[l][S],f[r-(1<<S)+1][S]);
	}
	ll Qmin(int l,int r){
		int S=log2(r-l+1);
		return min(g[l][S],g[r-(1<<S)+1][S]);
	}
	inline ll read(){ll d=0,f=0;char ch=getchar();while(ch>'9'||ch<'0'){if(ch=='-')f=1;ch=getchar();}while(ch>='0'&&ch<='9'){d=(d<<1)+(d<<3)+ch-'0';ch=getchar();}return f?-d:d;}
int main(){
	/*
	 7
	 5 2 4 2 8 8 11
	*/
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	n=rd;H=log2(n)+1;
	bool flag=true;
	for_(i,1,n){
		a[i]=rd;
		f[i][0]=g[i][0]=a[i];
		Max=max(Max,a[i]);
		if(i!=1&&a[i]<a[i-1])flag=false;
	}
	for_(j,1,H){
		for_(i,1,n){
			f[i][j]=max(f[i][j-1],f[i+(1<<(j-1))][j-1]);
			g[i][j]=min(g[i][j-1],g[i+(1<<(j-1))][j-1]);
		}
	}
	if(n<=5000){
		ll ans=0;
		for_(l,1,n){
			for_(r,l,n){
				ans=max(ans,Qmax(l,r)-Qmin(l,r)-(r-l+1));
			}
		}
		cout<<ans;
		return 0;
	}
	if(Max<=100){
		ll ans=0;
		for_(len,1,100){
			for_(l,1,n-len+1){
				int r=l+len-1;
				ans=max(ans,Qmax(l,r)-Qmin(l,r)-len);
			}
		}
		cout<<ans;
	}
	
	
	
	
	
	
	
	return 0;
}

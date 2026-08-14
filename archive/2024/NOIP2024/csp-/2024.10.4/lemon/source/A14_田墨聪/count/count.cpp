#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#include<map>
using namespace std;
#define ll long long
#define il inline
#define mod 1000000007
#define inv2 500000004
#define inv3 333333336
#define N 20005
il ll read() {
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9') {if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') {x=(x<<3)+(x<<1)+(c^48);c=getchar();}
	return x*f;
}
ll n,m,k,t;
ll x[N],y[N];
map<pair<ll,ll>,bool> mp;
il ll domino() {
	ll ans2=(n-1)*m%mod-2*t,ans3=n*(m-1)%mod-2*t;
	for(int i=1;i<=t;i++) {
		if(x[i]==1||x[i]==n) ans2++;
		if(y[i]==1||y[i]==m) ans3++;
		if(mp.count({x[i]-1,y[i]})) ans2++;
		if(mp.count({x[i],y[i]-1})) ans3++;
	}
	ans2=(ans2+mod)%mod,ans3=(ans3+mod)%mod;
	return (ans2+ans3)%mod;
}
il ll trimino() {
	ll ans2=(n-2)*m%mod-3*t,ans3=n*(m-2)%mod-3*t;
	for(int i=1;i<=t;i++) {
		if(x[i]==1||x[i]==n) ans2+=2;
		else {if(x[i]==2) ans2++;if(x[i]==n-1) ans2++;}
		if(y[i]==1||y[i]==m) ans3+=2;
		else {if(y[i]==2) ans3++;if(y[i]==m-1) ans3++;}
		if(mp.count({x[i]-1,y[i]})) {if(x[i]==2) ans2+=2;else ans2++;}
		else if(mp.count({x[i]-2,y[i]})) ans2++;
		if(mp.count({x[i],y[i]-1})) {if(y[i]==2) ans3+=2;else ans3++;}
		else if(mp.count({x[i],y[i]-2})) ans3++;
	}
	if(n==1||n==2) ans2=0;
	if(m==1||m==2) ans3=0;
	ans2=(ans2+mod)%mod,ans3=(ans3+mod)%mod;
	return (ans2+ans3)%mod;
}
il ll triL() {
	if(n==1||m==1) return 0;
	ll ans1,ans2,ans3,ans4;
	ans1=ans2=ans3=ans4=(n-1)*(m-1)-3*t;
	for(int i=1;i<=t;i++) {
		if((x[i]==1||x[i]==n)&&(y[i]==1||y[i]==m)) {
			if(x[i]==1&&y[i]==1) ans1+=2,ans2+=2,ans4+=2,ans3+=3;
			if(x[i]==1&&y[i]==m) ans1+=3,ans2+=2,ans3+=2,ans4+=2;
			if(x[i]==n&&y[i]==1) ans1+=2,ans2+=3,ans3+=2,ans4+=2;
			if(x[i]==n&&y[i]==m) ans1+=2,ans2+=2,ans4+=3,ans3+=2;
		}
		else {
			if(x[i]==1) ans1+=2,ans2++,ans3+=2,ans4++;
			if(x[i]==n) ans1++,ans2+=2,ans3++,ans4+=2;
			if(y[i]==1) ans1++,ans2+=2,ans3+=2,ans4++;
			if(y[i]==m) ans1+=2,ans2++,ans3++,ans4+=2;
		}
		if(mp.count({x[i]-1,y[i]})) ans1++,ans2++,ans3++,ans4++;
		if(mp.count({x[i],y[i]-1})) ans1++,ans2++,ans3++,ans4++;
		if(mp.count({x[i]-1,y[i]-1})) ans1++,ans2++;
		if(mp.count({x[i]-1,y[i]+1})) ans3++,ans4++;
	}
	for(int i=1;i<=t;i++) {
		if(mp.count({x[i]-1,y[i]})&&mp.count({x[i],y[i]-1})) ans3-=2;
		if(mp.count({x[i]-1,y[i]})&&mp.count({x[i],y[i]+1})) ans1-=2;
		if(mp.count({x[i]+1,y[i]})&&mp.count({x[i],y[i]-1})) ans2-=2;
		if(mp.count({x[i]+1,y[i]})&&mp.count({x[i],y[i]+1})) ans4-=2;
	}
	return ((ans1+ans2+ans3+ans4)%mod+mod)%mod;
}
il void mian() {
	n=read(),m=read(),k=read(),t=read();
	for(int i=1;i<=t;i++) {
		x[i]=read(),y[i]=read();
		mp[{x[i],y[i]}]=1;
	}
	if(k==2) {
		ll Ar=(n*m-t)%mod;
		ll ans1=Ar*(Ar-1+mod)%mod*inv2%mod;
		printf("%lld\n",(ans1-domino()+mod)%mod);
	}
	else {
		ll Ar=(n*m-t)%mod,cho=(Ar-2+mod)%mod;if(Ar<=1) cho=0;
		ll ans1=Ar*(Ar+mod-1)%mod*(Ar+mod-2)%mod*inv2%mod*inv3%mod;
		ll ans2=domino()*cho%mod;
		ll ans3=trimino(),ans4=triL();
		printf("%lld\n",(ans1-ans2+ans3+ans4+2*mod)%mod);
	}
}
il void clean() {
	mp.clear();
}
int main() {
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	ll T=read();
	while(T--) {
		mian();
		clean();
	}
	return 0;
}


#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
stack<int>st;
const int N=2e5+500,mod=1e9+7;
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
int a[N],cnt[N],sum[N],g[N],f[N];
pii calc(int x,int i) {
	int ct=cnt[i]-cnt[x];
	if(ct>30) {
		g[i]=g[x]+ct;
		f[i]=(f[x]-(ksm(2,g[x])-1)*a[x]%mod+(ksm(2,ct+g[x])*a[i]%mod)+(sum[i-1]-sum[x]+mod)+mod)%mod;
	}else{
		int pw=1;
		for(int j=0;j<ct;j++) pw*=2;
		if(((a[x]+a[i]-1)/a[i])>pw) {
//			cout<<"case1: ";
			g[i]=ct;
			f[i]=(f[x]+ksm(2,ct)*a[i]%mod+(sum[i-1]-sum[x]+mod)%mod)%mod;
		}else{
//			cout<<"case2: "<<f[x]+ksm(2,ct)*a[i]+(sum[i-1]-sum[x])<<" "<<ct+g[x]<<"\n";
			g[i]=g[x]+ct;
			f[i]=(f[x]-(ksm(2,g[x])-1)*a[x]%mod+(ksm(2,ct+g[x])*a[i]%mod)+(sum[i-1]-sum[x]+mod)%mod+mod)%mod;
		}
	}
	return pii(f[i]%mod,g[i]);
//	cout<<f[i]%mod<<"\n";
}
void work() {
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		cnt[i]=cnt[i-1];
		while(a[i]%2==0) {
			cnt[i]++;a[i]/=2;
		}
		sum[i]=sum[i-1]+a[i];
	}
	while(!st.empty()) st.pop();
	st.push(0);
	for(int i=1;i<=n;i++) {
		while(!st.empty()&&a[st.top()]<=a[i]) st.pop();
		int x=0;
		if(!st.empty()) x=st.top();
		st.push(i);
		cout<<i<<endl;
		pii tmp;int mn=0;
		for(int j=0;j<i;j++) {
			if(calc(j,i).fi>mn) {
				mn=calc(j,i).fi;tmp=calc(j,i);
			}
			cout<<calc(j,i).fi<<" ";
		}
		f[i]=tmp.fi,g[i]=tmp.se;
		cout<<f[i]<<"\n";
	}
	cout<<"\n";
}
signed main(){
	fil();
	int T=read();while(T--) work();
	return 0;
}


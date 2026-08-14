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
const int N=5e5+50;
int a[N],cnt[N];
signed main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int sum=0,ans=1e12;set<int>st;
	pii ansp;
	int ct=1;cnt[a[1]]++;
	for(int l=1,r=2;l<=n;l++) {
		
		while(ct<m&&r<=n) {
//			cout<<ct<<" ";
			cnt[a[r]]++;
			if(cnt[a[r]]==1) ct++;
			sum+=a[r];
			r++;
		}
//		if(r==n+1) r=n;
//		cout<<ct<<endl;
		if(ct==m) {
			if(sum<ans) {
				ans=sum;
				ansp=pii(l,r-1);
			}
		}
		if(cnt[a[l]]==1) ct--;
		cnt[a[l]]--;
//		st.erase(a[l]);
		sum-=a[l];
	}
	if(ans>=1e11) puts("-1 -1");
	else cout<<ansp.fi<<" "<<ansp.se<<endl;
	return 0;
}


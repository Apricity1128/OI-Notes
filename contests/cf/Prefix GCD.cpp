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
const int N=5e5+500;
int a[N];
void work() {
	int n=read();
	int mn=1e6,g=0;
	multiset<int>st;
	for(int i=1;i<=n;i++) a[i]=read(),mn=min(mn,a[i]),g=__gcd(a[i],g),st.insert(a[i]);
//	for(int i=1;i<=n;i++) {
//		int tmp=a[i];
//		while(tmp>1) {
//			if(vec.size()>0&&vec.back()==i) {
//				vec[low[tmp]][vec.size()-1].se++;
//				t[i].back()++;
//			}else vec[low[tmp]].push_back(pii(i,1)),t[i].push_back();
//			tmp=tmp/low[tmp];
//		}
//	}
//	for(int i=1;i<=cnt;i++) vec[i].sort(vec[i].begin(),vec[i].end(),[](pii a,pii b){
//		return a.se>b.se;
//	});
	int cur=mn;st.erase(st.find(mn));
	int ans=cur;
	for(int i=2;i<=n;i++) {
		mn=1e6;int nxt=0;
		for(int x:st) {
			if(__gcd(x,cur)<mn) {
				mn=__gcd(x,cur);nxt=x;
			}
		}
		st.erase(st.find(nxt));
		ans+=mn;
		cur=mn;
		if(mn==g) {
			ans+=(n-i)*g;break;
		}
	}
	cout<<ans<<"\n";

}
signed main(){
//	fil();
//	int m=1e5+100;
//	for(int i=2;i<=m;i++) {
//		if(!low[i]) prime[++cnt]=i,low[i]=cnt;
//		for(int j=1;j<=cnt&&i*prime[j]<=m;j++) {
//			low[i*prime[j]]=j;
//			if(i%prime[j]==0) break;
//		}
//	}
	int T=read();
	while(T--) work();
	return 0;
}


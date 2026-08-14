#include <bits/stdc++.h>
using namespace std;
struct sb{
	int s0,st,mi;
	vector<int> v1,v2;
	int sz() {return v1.size()+v2.size()+s0;}
	void inc() {v2.push_back(1);}
	void dec() {v1.push_back(-1);st++;}
};
sb merge(sb a,sb b){
	if(a.sz()>b.sz()) swap(a,b);
	int n=a.sz(),s1=a.v1.size(),s2=a.v2.size();
	vector<int> d(n),v1,v2;
	for(int i=0;i<s1;i++) d[i]=a.v1[i];
	for(int i=0;i<s2;i++) d[n-i-1]=a.v2[i];
	s1=b.v1.size();s2=b.v2.size();
	for(int i=0;i<s1&&i<n;i++) d[i]+=b.v1[i];
	for(int i=s1+b.s0;i<n;i++) d[i]+=b.v2[s2-i+s1+b.s0-1];
	int st=a.st+b.st,mi=st,ns=st,s0=0;
	for(int i=0;i<n;i++){
		mi=min(mi,ns+=d[i]);
		if(!d[i]) s0++;
		else if(d[i]<0) v1.push_back(d[i]);
		else v2.push_back(d[i]);
	}
	reverse(begin(v2),end(v2));
	return {s0,st,mi,v1,v2};
}
void solve(){
	int n;
	string s;
	cin>>n>>s;
	vector<int> fa(n),ans(n),vis(n);
	for(int i=1;i<n;i++) cin>>fa[i],fa[i]--;
	vector<sb> f(n);
	for(int i=n-1;~i;i--){
		if(s[i]=='0') f[i].inc();
		else f[i].dec();
		ans[i]=f[i].mi;
		if(i){
			int x=fa[i];
			if(vis[x]) f[x]=merge(f[x],f[i]);
			else vis[x]=1,swap(f[x],f[i]);
		}
	}
	for(int x:ans) cout<<x<<" ";
	cout<<"\n";
}
int main(){
	freopen("data.in","r",stdin);freopen("std.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int t;
	cin>>t;
	while(t--) solve();
	return 0;
}

#include <bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
void fil() {
	freopen("sample.in","r",stdin);
	freopen("sample.out","w",stdout);
}
string s[600];
string p;
int calc(string a,string b) {
	int sum=0;
	for(int i=0;i<a.size();i++) {
		if(a[i]!=b[i]) sum++;
	}
	return sum;
}
int n,m,d,tag;
string ans;
void dfs(int len) {
	if(tag==1) return ;
	if(len==m+1) {
		for(int i=1;i<=n;i++) {
			if(calc(p,s[i])>d) return;
 		}
 		tag=1;
 		ans=p;
 		return ;
	}
	for(int i='a';i<='z';i++) {
		p[len-1]=i;dfs(len+1);
	}
}
void work() {
	n=read(),m=read(),d=read();tag=0;
	for(int i=0;i<m;i++) p+='0';
	for(int i=1;i<=n;i++) cin>>s[i];
	if(m<=5) {
		dfs(1);
		if(tag==1) cout<<ans<<"\n";
		else puts("-1");
		return ;	
	}
	if(d==0) {
		for(int i=1;i<n;i++) {
			if(s[i]!=s[i+1]) return puts("-1"),void();
		}
		cout<<s[1]<<"\n";
		return ;
	}
	if(d==1) {
		for(int i=1;i<=n;i++) {
			
		}
	}
}
int main() {
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}

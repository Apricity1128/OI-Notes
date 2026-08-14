#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
}
const int N=1e5+500,mod=998244353;
char s[N];
int res=0,n;
#define ull unsigned long long
ull has[N],mi[N];
ull calc(int l,int r) {
	if(l==0) return has[r];
	else return has[r]-has[l-1]*mi[r-l+1];
}
void dfs(int len,string t) {
	if(len==n) {
		int ans=0;
		for(int i=0;i<t.size();i++) {
			if(i==0) has[i]=t[i];
			else has[i]=has[i-1]*131ull+t[i];
		}
		for(int i=0;i<(t.size()+1)/2;i++) {
			if(calc(0,i)==calc(t.size()-i-1,t.size()-1)) {
				ans+=(i+1);
				ans%=mod;
			}else{
			}
		}
		res+=ans;
		res%=mod;
		return ;
	}
	dfs(len+1,t+s[len+1]);
	dfs(len+1,t);
}
signed main(){
	fil();
	scanf("%s",s+1);
	n=strlen(s+1);
	mi[0]=1;
	for(int i=1;i<=n;i++) {
		mi[i]=mi[i-1]*131ull;
	}
	dfs(0,"");
	cout<<res%mod<<endl;		
	return 0;
}


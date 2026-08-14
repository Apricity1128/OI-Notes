#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
}
const int N=2e6+100;
char s[N];
const int mod=998244353;
#define ull unsigned long long
map<ull,int> mp;
int ksm(int a,int b){
	if(b==1) return a;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s;
}
stack<ull>has;
signed main(){
	int n=read(),ans=0;
	scanf("%s",s+1);
	stack<char>st,a;
	mp[0]++;
	for(int i=1;i<=n;i++) {
		if(!st.empty()&&st.top()==s[i] ) {
			st.pop();
			has.pop();
		}else{
			st.push(s[i]);
			if(!has.empty()) {
				int x=(has.top()*131+(s[i]-'a'+1));
				has.push(x);
			}else{
				has.push(s[i]-'a'+1);
			}
		}
		if(!has.empty()) {
			ans+=mp[has.top()];
			mp[has.top()]++;
		}
		else {
			ans+=mp[0];
			mp[0]++;
		}
	}
	cout<<ans<<endl;
	return 0;
}

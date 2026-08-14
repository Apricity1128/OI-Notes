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
	freopen("brackets.in","r",stdin);
	freopen("brackets.out","w",stdout);
}
const int N=5e5+5;
int ans[N],res,sum[N],f[N];
stack<int>st;
char str[N];
vector<int>s[N];
void dfs(int x,int fa) {
	vector<int>vec;
	f[x]=fa;
	if(str[x]=='(') {
		st.push(x); 
		ans[x]=ans[fa];
	}else {
		ans[x]=ans[fa];
		if(st.size()) {
			int t=st.top();st.pop();
			vec.push_back(t);
			ans[x]=ans[fa]+sum[f[t]]+1;
			sum[x]=sum[f[t]]+1;
		}
	}
	res^=(x*ans[x]);
	for(int y:s[x]) {
		dfs(y,x);
	}
	if(str[x]=='(') st.pop();
	for(int y:vec) {
		st.push(y);
	}
}
signed main(){
//	fil();
	int n=read();
	scanf("%s",str+1);
	for(int i=1;i<n;i++) s[read()].push_back(i+1);
	dfs(1,0);
	cout<<res<<endl;
	return 0;
}


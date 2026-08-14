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
vector<int>s[N],leaf;
void dfs(int x,int fa) {
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
	}
	if(s[x].size()==1&&x!=1) {
		leaf.push_back(x);		
	}
}
char t[N];
void work() {
	int n=read();
	leaf.clear();
	for(int i=1;i<=n;i++) s[i].clear();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	} 
	dfs(1,0);
	scanf("%s",t+1);
	int w=0;
	int m=strlen(t+1);
	
	int cnt0=0,cnt1=0,cntw=0;
	for(int x:leaf) {
		if(t[x]=='0') cnt0++;
		else if(t[x]=='1') cnt1++;
		else cntw++;
	}
	for(int i=1;i<=m;i++) {
		if(t[i]=='?') w++;
	}
	if(t[1]!='?') {
		int ans=0;
		if(t[1]=='0') ans=cnt1;
		if(t[1]=='1') ans=cnt0;
		ans+=(cntw+1)/2;
		cout<<ans<<"\n";return ; 
	} else{
		int ans=0;
//		cout<<cnt0<<" "<<cnt1<<" "<<cntw<<endl;
		if(cnt0>cnt1) {
			//先手选 1
			ans=cnt0;
			ans+=(cntw)/2; 
		}else if(cnt0<cnt1) {
			ans=cnt1;
			ans+=(cntw)/2;
		} else{
			if(cntw%2==0) {
				ans=cnt1+cntw/2;
			}else{
				//化先手为后手
				if((w-1-cntw)%2==1) {
					ans=cnt1+(cntw+1)/2;
				} else
					ans=cnt1+(cntw-1)/2;
			}
		}
		cout<<ans<<"\n";
		
	}
	
	
}
signed main(){
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}

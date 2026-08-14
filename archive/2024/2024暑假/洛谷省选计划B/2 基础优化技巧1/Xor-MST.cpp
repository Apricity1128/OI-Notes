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
const int N=2e5+500;
int a[N];
struct trie{
	int ch[N*32][2],cnt=1,siz[N*32],L[N*32],R[N*32];
	void insert(int id,int num) {
		int x=1;
		for(int i=30;~i;i--) {
			siz[x]++;
			if(num&(1<<i)) {
				if(!ch[x][1]) ch[x][1]=++cnt;
				x=ch[x][1];
			}else{
				if(!ch[x][0]) ch[x][0]=++cnt;
				x=ch[x][0];
			}
			if(!L[x]) L[x]=id;
			R[x]=id;
		}
		siz[x]++;
	}
	int query(int x,int dep,int num) {
		int ans=0;
		for(int i=dep;~i;i--) {
			if(num&(1<<i)) {
				if(ch[x][1]) x=ch[x][1];
				else x=ch[x][0],ans+=(1<<i);
			}else{
				if(ch[x][0]) x=ch[x][0];
				else x=ch[x][1],ans+=(1<<i);
			}
		}
		return ans;
	} 
	int dfs(int x,int dep) {
		if(ch[x][0]&&ch[x][1]) {
			int ans=2e9;
			for(int i=L[ch[x][0]];i<=R[ch[x][0]];i++) {
				ans=min(ans,query(ch[x][1],dep-1,a[i])+(1<<dep));
			}
			return dfs(ch[x][0],dep-1)+dfs(ch[x][1],dep-1)+ans;
		}
		if(ch[x][1]) return dfs(ch[x][1],dep-1);
		if(ch[x][0]) return dfs(ch[x][0],dep-1);
		return 0;
	}
	
}t;
signed main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}        
	sort(a+1,a+1+n);
	for(int i=1;i<=n;i++) {
		t.insert(i,a[i]);	
	}
	printf("%lld\n",t.dfs(1,30));
	
	return 0;
}         
          

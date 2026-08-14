#include <bits/stdc++.h>
#define ll long long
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
vector<int>s[N];
int f[N],tag,sum,ans;
void dfs(int x,int fa,int mid) {
	if(tag) return ;
	multiset<int>st;
	int son=0; 
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x,mid);
		st.insert(f[y]+1);
		son++;
	}
	int cnt=0;
	while(st.size()) {
		int mx=*(--st.end());
		st.erase(--st.end());
		if(mx>mid) tag=1;
		if(tag==1) return ;
		auto to=st.upper_bound(mid-mx);
		if(to==st.begin()) {
			//cannot find the other
			if(son%2==0&&x==1) {
//				if(st.size()==0) return f[x]=mx,void();
//				if(st.size()==1) return f[x]=*to,void();
				tag=1;return ;
			}else{
				if(st.size()==0) return f[x]=mx,void();
				if(cnt==1&&son%2==1) return tag=1,void();
				cnt=1;f[x]=mx;
			}
		} else {
			to--;st.erase(to);
		}	
	}
}
bool check(int mid) {
	tag=0;sum=0;
	memset(f,0,sizeof f);
	dfs(1,0,mid);
	if(tag==1||f[1]>mid) return false;
	return true;
}
int deg[N];
int main(){
//	fil();
	int n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();deg[u]++,deg[v]++;
		s[u].push_back(v);s[v].push_back(u); 
	} 
	ans=n-1;
	for(int i=1;i<=n;i++) {
		ans-=deg[i]/2;
	}
	int l=1,r=n,res=0;
	while(l<=r) {
		int mid=l+r>>1;
		if(check(mid)) {
			res=mid;r=mid-1;
		}else l=mid+1;
	}
	cout<<ans<<" "<<res<<endl;
	return 0;
}


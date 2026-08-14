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
const int N=5e5+5=5;
struct node{
	int ls,rs;
}s[N];
void dfs(int x) {
	if(!s[x].ls&&!s[x].rs) {
		qry[++tot]=(ask[x]);
		vis[ask[x]]=1;
		return ;
	}
	dfs(s[x].ls);dfs(s[x].rs);
}
int main(){
	//fil();
	int n=read(),q=read(),cnt=0;
	for(int i=1;i<=n;i++) {
		l[i]=read(),r[i]=read();
		int t=max(l[i],r[i]);
		if(t==l[i]) {
			s[pos[t]].ls=++cnt,s[pos[t]].rs=++cnt;
			pos[t]=cnt-1,pos[r[i]]=cnt;
			ask[cnt-1]=t,ask[cnt]=r[i];
		}
		if(t==r[i]) {
			s[pos[t]].rs=++cnt,s[pos[t]].ls=++cnt;
			pos[t]=cnt-1,pos[l[i]]=cnt;
			ask[cnt-1]=t,ask[cnt]=l[i];
		}
	}
	dfs(1);
	for(int i=0;i<=tot;i++) {
		int p=max(qry[i],qry[i+1])；
		c.push_back(p);//=p; 
	}
	sort(c.begin(),c.end());
	for(int i=0;i<c.size();i++) {
		if(c[i])
	}
	int ans=1;
	for(int i=1;i<=n;i++) {
		if(!vis[i]) {
			
			ans=(ans*lower_bound(c.begin(),c.end(),i));
		}
	}	
	return 0;
}


#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,ll>
#define fi first
#define se second
using namespace std;
inline int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("a.in","r",stdin);
	freopen("data.out","w",stdout);
}
int tot/*from 1*/;int tot2;
const int N=3e5+500*2,SN=800;
int key[N],vis[N],to[N],symbol[N],sum[SN*2][SN*2],p[N],qvis[N],tmp_sum[N],b[N];
ll tagkey[N],suma[N],a[N],tag[N];
vector<int>vec/*key node*/,query_vec,ask_pos;
int n;
int U,Q;
void dfs(int x) {
	if(vis[x]) {	
		query_vec.push_back(x);
		if(vec.size()) {
			++tot;
			query_vec.push_back(vec[0]);
			to[tot]=x;
			for(int y:vec) {
				symbol[y]=tot;
			}
			vec.clear();
		}
		return ;
	}
	vis[x]=1;	
	if(!key[x]) {
		vec.push_back(x);
	}else{
		query_vec.push_back(x);
		if(vec.size()!=0) {
			++tot;
			query_vec.push_back(vec[0]);
			to[tot]=x;
			for(int y:vec) {
				symbol[y]=tot;
			}
			vec.clear();
		}
	}
	dfs(p[x]);
}
void dfs2(int x) {
	if(vis[x]) return ;
	vis[x]=1;
	if(!key[x]) {
		a[x]+=tag[symbol[x]];
		dfs2(p[x]);
	}else{
		a[x]+=tagkey[x];
		dfs2(p[x]);
	}
}
ll ans;
void query_dfs(int rt,int x,int l,int r,int nl,int nr) {
	if(qvis[x]) return ;
	qvis[x]=1;
	if(key[x]) {
		if(x<=r&&l<=x) ans+=tagkey[x];
		query_dfs(rt,p[x],l,r,nl,nr);
	} else{
		ans+=1ll*(sum[symbol[x]][nr]-sum[symbol[x]][nl])*tag[symbol[x]];
		query_dfs(rt,to[symbol[x]],l,r,nl,nr);
	}
}
inline ll query(int l,int r) {
	ans=suma[r]-suma[l-1];
	int nl=lower_bound(b+1,b+1+tot2,l-1)-b,nr=lower_bound(b+1,b+1+tot2,r)-b;
	for(int x:query_vec) {
		if(!qvis[x]) query_dfs(x,x,l,r,nl,nr);
	}
	for(int x:query_vec) {
		qvis[x]=0;
	}
	return ans;
}
void upd_dfs(int rt,int cnt,int x,ll v) {
	if(x==rt) {
		if(cnt==0) cnt=1;
		else return ;
	}
	if(key[x]) {
		tagkey[x]+=v;
		upd_dfs(rt,cnt,p[x],v);
	}else{
		tag[symbol[x]]+=v;
		upd_dfs(rt,cnt,to[symbol[x]],v);
	}
}
void clear_upd(int x) {
	if(!vis[x]) return ;
	vis[x]=0;
	if(key[x]) {
		clear_upd(p[x]);
	}else{
		clear_upd(to[symbol[x]]);
	}
}
struct node{
	int typ,l,r;
}ask[N],q[N];
int main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) p[i]=read();
	int m=read();
	int B=600;
	for(int i=1;i<=m;i++) {
		int typ=read(),l=read(),r=read();
		ask[i]=node{typ,l,r};
	}
	int cnt=0;
	for(int i=1;i<=min(m,(n>150000?(m*2):(10000500)));i++) {
		q[++cnt]=ask[i];
		if(cnt==1) {
			for(int j=1;j<=n;j++) {
				if(!vis[j]) dfs2(j);
			}
			for(int j=1;j<=n;j++) suma[j]=suma[j-1]+a[j];
			for(int j=1;j<=n;j++) tag[j]=vis[j]=key[j]=symbol[j]=to[j]=tagkey[j]=0;
			for(int j=1;j<=tot;j++) {
				for(int k=1;k<=tot2;k++) sum[j][k]=0;
			}
//			memset(tag,0,sizeof tag);memset(vis,0,sizeof vis);
//			memset(key,0,sizeof key);memset(symbol,0,sizeof symbol);
			tot=0;
			int cnt2=0;
			for(int j=i;j<=i+B-1&&j<=m;j++) {
				if(ask[j].typ==2) {	
					key[ask[j].l]=1;
				}
				if(ask[j].typ==3) {
					key[ask[j].l]=key[ask[j].r]=1;
				}
				if(ask[j].typ==1) {
					b[++cnt2]=ask[j].l-1;b[++cnt2]=ask[j].r;
				}
			}
			sort(b+1,b+1+cnt2); tot2=unique(b+1,b+1+cnt2)-b-1;
			query_vec.clear();
			for(int j=1;j<=n;j++) {
				if(key[j]&&!vis[j]) dfs(j);
			}
			for(int j=1,k=1;j<=n&&k<=tot2;) {
				while(j<=b[k]) {
					sum[symbol[j]][k]++;
					j++;
				}
				k++;
			}
			for(int j=1;j<=tot;j++) {
				for(int k=1;k<=tot2;k++) sum[j][k]+=sum[j][k-1];
			}
			for(int j=1;j<=n;j++) vis[j]=0;
		}
		if(cnt==B) {
			cnt=0;
		}
		if(ask[i].typ==1) {		
			int l=ask[i].l,r=ask[i].r;
			printf("%lld\n",query(l,r));
		}
		if(ask[i].typ==2) {	
			upd_dfs(ask[i].l,0,ask[i].l,ask[i].r);
		}
		if(ask[i].typ==3) {
			swap(p[ask[i].l],p[ask[i].r]);
		}
	}
	return 0;
}

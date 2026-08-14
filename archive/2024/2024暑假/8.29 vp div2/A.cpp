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
int a[N],cnt[N];
pii p[N];
vector<int>id[N];
int n,m,k;
struct bit{
	#define lowbit(x) (x&-x)
	int t[N];
	void upd(int x,int k) {
		while(x<=n) {
			t[x]+=k,x+=lowbit(x);
		}
	}
	int qry(int x) {
		int ans=0;
		while(x) {
			ans+=t[x],x-=lowbit(x);
		}
		return ans;
	}
	int ask(int l,int r) {
		return qry(r)-qry(l-1);
	}
}t;
int c[N];
map<int,int>mp[N];
set<pii>st;
void work() {
	n=read(),m=read(),k=read();
	st.clear();
	for(int i=1;i<=n;i++) id[i].clear(),t.t[i]=0;
	for(int i=1;i<=m;i++) mp[i].clear(),c[i]=0;
	for(int i=1;i<=m;i++) {
		int l=read(),r=read();
		p[i]=pii(l,r);
	}
	sort(p+1,p+1+m);
	for(int i=1;i<=m;i++) {
		if(id[p[i].se].size()<=1) id[p[i].se].push_back(i);
	}
	int j=1;
	int ans=0;
	for(int i=1;i<=n;i++) {
		while(p[j].fi<=i&&j<=m) {
			t.upd(p[j].se,1);
			j++;
		}
		if(t.qry(n)-t.qry(i-1)==0) {
			ans++;
		}
		if(t.qry(n)-t.qry(i-1)==1) {
			int l=i,r=n,res;
			while(l<=r) {
				int mid=(l+r)/2;
				if(t.ask(i,mid)==1) {
					res=mid;
					r=mid-1;
				}else{
					l=mid+1;
				}
			}
			c[id[res].front()]++;
		}else if(t.qry(n)-t.qry(i-1)==2) {
			int l=i,r=n,res;
			while(l<=r) {
				int mid=(l+r)/2;
				if(t.ask(i,mid)==2) {
					res=mid;
					r=mid-1;
				}else{
					l=mid+1;
				}
			}
			//has 2
			if(id[res].size()==2) {
//				cout<<id[res][0]<<endl;
				if(p[id[res].back()].fi<=i) {
					int aa=id[res].front(),bb=id[res].back();
					if(aa>bb) swap(aa,bb);
					mp[aa][bb]++;
					st.insert(pii(aa,bb));
					continue;
				}
				
			}
			l=i,r=res-1;
			int res2=0;
			while(l<=r) {
				int mid=(l+r)/2;
				if(t.ask(i,mid)==1) {
					res2=mid;
					r=mid-1;
				}	else {
					l=mid+1;
				}
			}
			int aa=id[res].front(),bb=id[res2].front();
			if(aa>bb) swap(aa,bb);
			mp[aa][bb]++;
			st.insert(pii(aa,bb));
		}
	}
	int res=0;
	for(pii node:st)  {
		res=max(mp[node.fi][node.se]+c[node.fi]+c[node.se],res);
	}
	vector<int>vec;
	for(int i=1;i<=m;i++) {
		vec.push_back(c[i]);
	}
	sort(vec.begin(),vec.end());
	if(vec.size()>=2) {
		res=max(res,vec.back()+vec[vec.size()-2]);
	}
	cout<<ans+res<<endl;
	
}
signed main(){
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}


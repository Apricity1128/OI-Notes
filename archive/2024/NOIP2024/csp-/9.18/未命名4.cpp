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
struct node{
	int val,x,y,z,id;
	bool operator < (const node b) const{
		return val>b.val;
	}
};

priority_queue<node> q;
const int N=1e6+5;
int val[N],a[N],trans[N*4],tot,n,m,k,s[N],del[N*4],add[N*4];
set<int>st;
void ask(int id,int siz) {
	if(add[id]==-1) {
//		cout<<siz<<endl;
		for(int i=1;i<=siz;i++) st.insert(i);
		return ;
	}
	ask(trans[id],siz);
	st.erase(del[id]);st.insert(add[id]);
//	cout<<del[id]<<" "<<add[id]<<"!"<<endl;
}
//map<int,vector<int> >mp;
int mp[N];pii b[N];int c[N];
void work() {
	n=read(),m=read(),k=read();
	for(int i=1;i<=tot;i++) val[i]=trans[i]=add[i]=del[i]=0;
	tot=0; 
	for(int i=1;i<=n;i++) a[i]=s[i]=mp[i]=0;
	while(!q.empty()) q.pop();
	vector<pii>ans;
	for(int i=1;i<=n;i++) {
		a[i]=read();b[i]=pii(a[i],i);c[i]=a[i];
	}
	sort(a+1,a+1+n);sort(b+1,b+1+n);
	for(int i=1;i<=n;i++) mp[i]=b[i].se;
	for(int i=1;i<=n;i++) {
		s[i]=s[i-1]+a[i];
	}
	int las=0,tot=0;
	for(int i=n;i>=1;i--) {
		tot++;
		add[tot]=-1;
		q.push(node{s[i],i,n+1,n+1,tot});
		while(!q.empty()) {
			auto t=q.top();q.pop();
			if(t.val>m) {
				while(!q.empty()) q.pop();
				break;
			}
			k--;
			ans.push_back(pii(i,t.val));
			las=t.id;
			if(k==0) {					int sum=0;

				if(m==10000000000000) {
						ask(t.id,i);
//						cout<<st.size()<<" "<<ans.back().fi<<endl;
					for(int x:st) {
//						cout<<mp[x]<<" ";sum+=c[mp[x]];
					}
				}
//					vector<int>p(n+10);
//					for(int i=0;i<ans.size();i++) {
//						p[ans[i].fi].push_back(ans[i].se);
//					}
//				} 
//				sort(ans.begin(),ans.end(),[](pii a,pii b){
//					if(a.fi==b.fi) {
//						return a.se<b.se;
//					}
//					return a.fi>b.fi;
//				});;

				cout<<ans.size()<<endl;if(ans.size()==0) return ;
				
				for(pii c:ans) printf("%lld %lld\n",c.fi,c.se);
//				if(m==10000000000000) while(1){
//				}
				ask(t.id,i);
					for(int x:st) {
						cout<<mp[x]<<" ";sum+=c[mp[x]];
					}			
				assert(st.size()==ans.back().fi&&sum==ans.back().se);

				cout<<"\n";st.clear();
				return;
			}
			int x=t.x,y=t.y,z=t.z;
			int idd=t.id;
			if(y+1<z&&t.val-a[y]+a[y+1]<=m) {
				tot++;
				q.push(node{t.val-a[y]+a[y+1],x,y+1,z,tot});trans[tot]=t.id;
				del[tot]=y;
				add[tot]=y+1;
			}
			if(x>0&&x+1<y&&t.val-a[x]+a[x+1]<=m) {
				tot++;
				q.push(node{t.val-a[x]+a[x+1],x-1,x+1,y,tot});trans[tot]=t.id;
				del[tot]=x;add[tot]=x+1;
			}
		}
	}
	cout<<ans.size()<<endl; if(ans.size()==0) return ;
	for(pii c:ans) printf("%lld %lld\n",c.fi,c.se);
	ask(las,1);
	for(int x:st) {
		cout<<mp[x]<<" ";
	}
	cout<<"\n";st.clear();
}
signed main(){
//	fil();
	int T=read();while(T--) work();
	return 0;
}
 

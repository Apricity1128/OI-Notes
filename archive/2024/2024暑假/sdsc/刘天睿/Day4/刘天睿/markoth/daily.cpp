#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int mod=998244353;
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
const int N=1e6+100;
pii node[N];set<int>s;map<int,int>q;	vector<pii>vec;

signed main() {
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		int x=read(),y=read();
		node[i]=pii(x,y);
	}
	for(int i=1;i<=n;i++) {
		for(int j=i+1;j<=n;j++) {
			int k=((node[j].se-node[i].se))*ksm((node[j].fi-node[i].fi),mod-2)%mod;
			if(node[j].fi==node[i].fi) k=1e9;
			int b=(node[i].se-k*node[i].fi%mod+mod)%mod;
			if(node[j].fi==node[i].fi) b=node[i].fi;
//			db b=node[i].y-k*(1.0*node[i].x);
//			cout<<i<<" "<<j<<" "<<k<<endl;
//			q[k]++;
			vec.push_back(pii(k,b));
//			s.insert(b);
//			q[b].push_back(k);
//			cnt++;
		}
	}
	sort(vec.begin(),vec.end());
	vec.erase(unique(vec.begin(),vec.end()),vec.end()); 
	int cnt=vec.size();
	int ans=cnt*(cnt-1)/2;
	for(pii x:vec) s.insert(x.fi),q[x.fi]++;
	for(int x:s) {
		int y=q[x];
		ans-=(y*(y-1)/2);
	}
	cout<<ans<<endl;
	return 0;
}


#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
void fil() {
//	freopen("money.in","r",stdin);
//	freopen("money.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define db double
map<vector<int>,db>mp; 
db res=1e5;
const int N=1e5+5;
int n;
vector<int>_res;
int tag=0;
void dfs(vector<int>v,db ans) {
//	for(int x:v) cout<<x<<" ";
//	cout<<endl;
//	cout<<ans<<endl;
	if(ans>3.001) return ;
	if(tag) return ;
	for(int i=0;i<v.size();i++) {
		if(v[i]!=(i+1)) break;
		if(i==v.size()-1) {
			tag=1;
			cout<<_res.size()<<endl;
			for(int x:_res) {
				for(int j=1;j<=n;j++) {
					if(x&(1<<j-1)) putchar('1');
					else putchar('0');
				}
				putchar('\n');
			}
		}
	}
	if(mp.find(v)!=mp.end()&&mp[v]<ans) {
		return ;
	}
	mp[v]=ans;
	for(int s=0;s<(1<<n);s++) {
		vector<int>q,t=v;
		db cnt=0;
		for(int i=1;i<=n;i++) {
			if(s&(1<<(i-1))) q.push_back(i-1),cnt++;
		}
		if(q.size()<=1) continue;
		int tmp=v[q[q.size()-1]];
		for(int i=q.size()-1;i>=1;i--) v[q[i]]=v[q[i-1]]; //swap(v[q[i]],v[q[i+1]]);
		v[q[0]]=tmp;
		_res.push_back(s);
		dfs(v,ans+(1.00/cnt));
		v=t;
		_res.pop_back();
	}
}
vector<int>v;
void work1() {
	dfs(v,0);
//	cout<<res<<endl;
}
int p[N];
int main() {
//	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		p[i]=read();		
		v.push_back(p[i]);
	}
//	if(n<=10) work1();
//	else{
		int cnt=0;vector<pii>ans;
		for(int i=1;i<=n;i++) {
			if(p[i]!=i) {
				cnt++;
				ans.push_back(pii(i,p[i]));
				swap(p[i],p[p[i]]);
			}
		}
		cout<<cnt<<endl;
		for(int i=0;i<cnt;i++) {
			for(int j=1;j<=n;j++) {
				if(j==ans[i].fi||j==ans[i].se) putchar('1');
				else putchar('0');
			}
			putchar('\n');
		}
		
//	}
	return 0;
}


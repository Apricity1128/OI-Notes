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
struct multisets{
	struct node{
		int val,x,y,z;
		bool operator < (const node b) const{
			return val>b.val; 
		}		
	};
	priority_queue<node>q;
	vector<int>g,ans;
	int l,r;
	void init() {
		sort(g.begin(),g.end());
		ans.push_back(-1);
		int sum=0; 
		for(int i=0;i<=g.size();i++) {
			if(l<=i&&i<=r) {
				q.push(node{sum,i-1,g.size(),g.size()});
			}
			if(i<g.size())	sum+=g[i];
		}
	}
	int calc(int k) {
		if(k<ans.size()&&ans[k]!=-1) {
			return ans[k];
		}		
		if(q.empty()) return ans.push_back(-1),-1;
		auto t=q.top();q.pop();
		ans.push_back(t.val);
		if(t.y+1<t.z) q.push(node{t.val-g[t.y]+g[t.y+1],t.x,t.y+1,t.z});
		if(t.x>=0&&t.x+1<t.y) q.push(node{t.val-g[t.x]+g[t.x+1],t.x-1,t.x+1,t.y});
		return ans[k];
 	}
}s[N],t[N]; 
struct arrays{
	int val,x,y;
	bool operator < (const arrays b) const{
		return val>b.val; 
	}
};
bool cmp(multisets aa,multisets bb/*vector <int> a,vector <int> b*/) {
	vector<int>a=aa.ans,b=bb.ans;
	int ans1=0,ans2=0;
	ans1=a[2]-a[1];
	ans2=b[2]-b[1];
	return ans1<ans2;
}
priority_queue<arrays>q; 
signed main(){
//	fil();
	int n=read(),m=read(),k=read(),tot=0,sum=0;
	for(int i=1;i<=n;i++) {
		int a=read(),c=read();s[a].g.push_back(c);
	}
	for(int i=1;i<=m;i++) {
		int l=read(),r=read();		s[i].l=l,s[i].r=r;
		s[i].init();
		if(s[i].calc(1)==-1) {
			while(k--) puts("-1");
			return 0;
		}else if(s[i].calc(2)!=-1) {
			t[++tot]=s[i];
		}
		sum+=s[i].ans[1];
	}
	sort(t+1,t+1+tot,cmp);
	for(int i=1;i<=tot;i++) t[i].calc(1),t[i].calc(2);
	q.push(arrays{sum,0,0});
	while(k--) {
		if(q.empty()) {
			puts("-1");continue;
		}
		auto tmp=q.top();q.pop();
		printf("%lld\n",tmp.val);int sum=tmp.val;
		if(tmp.x>0&&t[tmp.x].calc(tmp.y+1)!=-1) q.push(arrays{sum+t[tmp.x].ans[tmp.y+1]-t[tmp.x].ans[tmp.y],tmp.x,tmp.y+1});
		if(tmp.x+1<=tot) q.push(arrays{sum+t[tmp.x+1].ans[2]-t[tmp.x+1].ans[1],tmp.x+1,2});
		if(tmp.y==2&&tmp.x+1<=tot) {
			q.push(arrays{sum-(t[tmp.x].ans[2]-t[tmp.x].ans[1])+t[tmp.x+1].ans[2]-t[tmp.x+1].ans[1],tmp.x+1,2});
		}
	}
	
	return 0;
}



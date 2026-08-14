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
	int val,x,y;
	bool operator < (const node b) const{
		return val>b.val; 
	}
};
priority_queue<node>q;
const int N=2e5+500;
bool cmp(vector <int> a,vector <int> b) {
	int ans1=0,ans2=0;
	if(a.size()==1) {
		ans1=-a[0];
	}else ans1=a[1]-a[0];
	if(b.size()==1) {
		ans2=-b[0];
	}else ans2=b[1]-b[0];
	return ans1<ans2;
}
vector<int>s[N];
signed main(){
//	fil();
	int n=read(),k=read(),cnt=0,ans=0;
	int sum=0;
	for(int i=1;i<=n;i++) {
		int m=read();
		for(int j=1;j<=m;j++) s[i].push_back(read()); 
		sum+=s[i][0];
	}
	if(k==1) return printf("%lld\n",sum),0;
	for(int i=1;i<=n;i++) sort(s[i].begin(),s[i].end());
	sort(s+1,s+1+n,cmp);
	cnt++;ans=sum;

	if(s[1].size()>=2) sum=(sum-s[1][0]+s[1][1]);
	q.push(node{sum,1,2});
	for(int i=1;i<=n;i++) {
		for(int x:s[i]) cout<<x<<" ";
		cout<<endl;
	}
//	cout<<s[2][0];return 0;
	while(!q.empty()){
		auto t=q.top();q.pop();
		ans+=t.val;cnt++;int sum=t.val;
		cout<<cnt<<" "<<sum<<" "<<t.x<<" "<<t.y<<endl;
		if(cnt==k) {
			printf("%lld\n",ans);
			return 0;
		}		
		if(t.y+1<=s[t.x].size()) q.push(node{sum-s[t.x][t.y-1]+s[t.x][t.y+1-1],t.x,t.y+1});
		if(t.x+1<=n&&s[t.x+1].size()>=2) q.push(node{sum-s[t.x+1][0]+s[t.x+1][1],t.x+1,2});
		if(t.y==2&&t.x+1<=n&&s[t.x+1].size()>=2) {
			q.push(node{sum-(s[t.x][1]-s[t.x][0])-s[t.x+1][0]+s[t.x+1][1],t.x+1,2});
		}
	}
	
	return 0;
}


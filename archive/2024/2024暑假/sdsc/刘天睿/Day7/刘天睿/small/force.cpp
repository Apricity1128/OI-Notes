#include<bits/stdc++.h>
#define ll long long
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
	freopen("small.in","r",stdin);
	freopen("small.out","w",stdout);
}
const int N=5e4+500;
int s[N],a[N],p[N];
int n,k;
vector<vector<int> >ans;
void dfs(int x) {
//	cout<<k<<endl;
//	for(int i=1;i<=n;i++) cout<<a[i]<<" ";
//	cout<<endl;
	if(x==k) {
		for(int i=k;i<=n;i++) {
			int sum=0;
			for(int j=i-k+1;j<=i-1;j++) sum+=a[j];
			a[i]=s[i-k+1]-sum; 
		}
		for(int i=1;i<=n;i++) p[i]=0;
		for(int i=1;i<=n;i++) {
			if(a[i]<=0||a[i]>n) return ;
			if(p[a[i]]) return ;
			p[a[i]]=1;
		} 
		vector<int>vec;
		for(int i=1;i<=n;i++) vec.push_back(a[i]);
		ans.push_back(vec);
		return ;
	}
	for(int i=1;i<=n;i++) {
		if(x<=k-1) a[x]=i;
//		else {
//			int sum=0;
//			for(int j=1;j<k-1;j++) sum+=a[j];
//			if(sum>=s[1]) return ;
//			a[x]=sum-a[1];
//		}
		dfs(x+1);
	}
}
int res;
void work() {
	n=read(),k=read();
	for(int i=1;i<=n-k+1;i++) {
		s[i]=read();
	}
	ans.clear();
	dfs(1);
	int t=ans.size();

	cout<<ans.size()<<"\n";
	for(auto x:ans) {
		int t=0;
		for(int y:x) {
			cout<<y<<" ";
		}
		cout<<"\n";
	}res=t;
}
int main() {
	fil();
	int T=read();
	while(T--) work(); 
	return 0;
}

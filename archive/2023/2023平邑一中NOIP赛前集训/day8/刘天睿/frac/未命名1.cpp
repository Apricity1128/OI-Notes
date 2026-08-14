#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("kitty.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
const int N=2e5+100;
struct dsu{
	int f[N],siz[N];
	void init(){
		for(int i=1;i<=N-100;i++) f[i]=i,siz[i]=1;
	}
	int find(int x){
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	void merge(int a,int b){
		int u=find(a),v=find(b);
		if(u==v) return ;
		if(siz[u]>siz[v]) swap(u,v);
		f[u]=v;
		siz[v]+=siz[u];
		return ;
	}
}d;
vector<int>s[N];
int main(){
//	fil();
	int n=read(),m=read();
	for(int i=0;i<m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
		du[u].val++,du[v].val++;
	}
	d.init();
	for(int i=1;i<=n;i++) sort(s[i].begin(),s[i].end());
	for(int i=1;i<=n;i++) {
		int mex=0;
		for(int j=0;j<s[i].size();j++) {
			int y=s[i][j];
			if(y==mex+1) {
				mex=y;
			}else{
				break;
			}
			if(y>i) break;
		}
		mex++;
	}
	vector<int>v;
	int cnt=0;
	for(int i=1;i<=n;i++) {
		if(d.f[i]==i) {
			cnt++;
			v.push_back(d.siz[i]);
		}
	}
	cout<<cnt<<endl;
	sort(v.begin(),v.end());
	for(int i=0;i<v.size();i++) printf("%d ",v[i]);	
	return 0;
}


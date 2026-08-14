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
#define db double
const int N=2e6+500; 
const db eps=1e-8;
int a[N],f[N],siz[N],b[N],low[N],prime[N],p[N],m;
int find(int x) {
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
void merge(int u,int v) {
	int x=find(u),y=find(v);
	if(x==y) return ;
	if(siz[x]<siz[y]) {
		swap(x,y);
	}
	f[y]=x;
	siz[x]+=siz[y];
}
vector<int>vec[N];
void work() {
	int n=read(),k=read(),cnt=0;
	for(int i=1;i<=2*n;i++) f[i]=i,siz[i]=1;
	for(int i=1;i<=n;i++) a[i]=read(),b[i-1]=a[i],b[i-1+n]=a[i],cnt+=(a[i]==1)*n;
	set<int>st;
	for(int i=1;i<2*n;i++) {
		int t=b[i];
		while(t>1) {
//			cout<<t<<endl;
			st.insert(low[t]);
			vec[low[t]].push_back(i);
			t=t/prime[low[t]];
			if(t==1) break;
		} 
	}
	for(int x:st) {
		vec[x].erase(unique(vec[x].begin(),vec[x].end()),vec[x].end());
		for(int j=1;j<vec[x].size();j++) {
			if(vec[x][j]-vec[x][j-1]<=k) {
//				cout<<x<<endl;
//				cout<<vec[x][j]<<" "<<vec[x][j-1]<<endl;
				merge(vec[x][j],vec[x][j-1]);
			}
		}
		vec[x].clear();
	}
	for(int i=1;i<2*n;i++) {
//		cout<<b[i]<<" ";
		if(b[i]==1){
			continue;
		} 
		if(find(i)==i) {
			cnt++;
//			cout<<"!"<<i<<endl;
		}else{
//			cout<<"?"<<i<<endl;
		}
	}	
	cout<<cnt<<"\n";
}
signed main(){
//	fil();
	p[1]=0;
	m=1e6;
	int cnt=0;
	for(int i=2;i<=m;i++) {
		if(!p[i]) {
			prime[++cnt]=i;
			low[i]=cnt;
		}
		for(int j=1;j<=cnt&&i*prime[j]<=m;j++) {
			low[i*prime[j]]=j;
			p[i*prime[j]]=1;
			if(i%prime[j]==0) break;
		}
	}
//	cout<<prime[1]<<" "<<prime[100]<<endl;
	for(int i=1;i<=10;i++) {
//		cout<<prime[low[i]]<<" ";
	}
	int T=read();
	while(T--) work();
	return 0;
}

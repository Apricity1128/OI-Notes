#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
int n,a[N]; 
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
int f[N];
int maxx;
void init(){
	for(int i=1;i<=n;i++) f[i]=i;
}
int find(int x){
	if(f[x]==x) return x;
	else return f[x]=find(f[x]);
}
int merge(int a,int b){
	int x=find(a),y=find(b);
//	cout<<x<<" "<<y<<endl;
	if(x==y) return false;
	else {
		f[x]=y;
		return 1;
	}
}
const int SN=4e3;
vector<int> cnt[SN];
struct E{
	int u,v,w;
}edge[N];
//int edge[N];
bool cmp(E a,E b){
	return a.w>b.w;
}
const int M=1e7+10;
int vis[N];
vector<int>s[M];
int kru(){
	int cnt=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j*j<=a[i];j++) {
			if(a[i]%j==0) {
				s[j].push_back(i);	
				s[a[i]/j].push_back(i);
			}
		}
	}
	//trie树 卡特兰数
	init();
	sort(a+1,a+1+n);
	for(int i=a[n];i>=1;i--) {
		if(!s[i].size()) continue;
		int las=s[i][0];
		for(int j=1;j<s[i].size();j++){
			int y=s[i][j];
			if(merge(las,y)) {
				++cnt;		
				if(cnt==n-1) return i;
				las=y;
			}

		}
		
	}
}
int main(){
//	freopen("useless.in","r",stdin);
//	freopen("useless.out","w",stdout);
	n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	cout<<kru();
	return 0;
}

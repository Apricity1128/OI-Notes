#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e5+100;
int read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
void file(){
	freopen("message.in","r",stdin);
	freopen("message.out","w",stdout);
}
//int b[N],c[N];
vector<int>b[N],c[N];
struct T{
	int son[N*8][2],cnt;
	int f[N*8],tag[N*8];
	void insert(int x){
		int u=0;
		for(int i=0;i<b[x].size();i++) {
			int c=b[x][i];
			if(!son[u][c]) {
				son[u][c]=++cnt;
			}
			u=son[u][c];
		}
		tag[u]++;
		f[u]++;
	}
	void dp(int x){
		for(int i=0;i<=1;i++) {
			if(!son[x][i]) continue;
			dp(son[x][i]);
			f[x]+=f[son[x][i]];
		}
	}
	int find(int x){
		int u=0,ans=0;
		for(int i=0;i<c[x].size();i++) {
			int d=c[x][i];
//			cout<<f[u]<<" ";			
ans+=(tag[u]);

			if(!son[u][d]) {
//				cout<<"#1 ";
				return ans;
			}
			u=son[u][d];
		}
//		cout<<"#2 ";
		return ans+f[u];
	}
}t;
int main(){
	file();
	int n,m;
	cin>>m>>n;
	for(int i=1;i<=m;i++) {
		int len=read();
		for(int j=1;j<=len;j++) {
			int x=read();
			b[i].push_back(x);
		}
		t.insert(i);
	}
	t.dp(0);
	for(int i=1;i<=n;i++) {
		int len=read();
		for(int j=1;j<=len;j++) {
			int x=read();
			c[i].push_back(x);
		}
		printf("%d\n",t.find(i));
//		cout<<t.find(i)<<endl;
	}
	
	return 0;
}


#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
}
const int N=1e5+5;
struct node{
	int v,w;
};
vector<node>s[N];
int op(int x,int y) {
	//Is x been kz y
	if(x==y) return 0;
	if(x==3) return 0;
	if(y==3) return 1;
	if(y==4) return 0;
	if(x==4) return 1;
	return 1;
}
bool tag=0;
int a[N];
int main() {
//	fil();
	freopen("game.out","r",stdin);
	string st;
	cin>>st;
	int n=1882,m;
	if(st[0]=='N') {
		printf("OK");
		return 0;
	}
	for(int i=1;i<=n;i++) {
		char c;cin>>c;a[i]=c-'A'+1; 
	}
	for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	cout<<endl;
	freopen("game2.in","r",stdin);
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		if(w==0) {
			if(op(a[v],a[u])==1) {
				cout<<"WA\n";
				cout<<u<<" "<<a[u]<<" "<<v<<" "<<a[v]<<" "<<w<<endl;
			}
		} else{
			if(op(a[v],a[u])==0) {
				cout<<"WA\n";
				cout<<u<<" "<<a[u]<<" "<<v<<" "<<a[v]<<" "<<w<<endl;
			}
		}
//		 s[u].push_back(node{v,w});
//		if(w==0) s[v].push_back(node{u,w});
	}
	return 0;
//	for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	
	for(int i=1;i<=n;i++) {
		cout<<i<<endl;
		for(int j=0;j<s[i].size();j++) {
			int v=s[i][j].v,w=s[i][j].w;
			if(w==0) {
				if(op(a[v],a[i])==1) {
					puts("WA");return 0;
				} 
			} else{
				if(op(a[v],a[i])==0) {
					puts("WA");return 0;
				}
			}
		}
	}
	puts("OK");
	return 0;
}


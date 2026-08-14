#include <bits/stdc++.h>
#define int long long
using namespace std;
namespace GTR {
	const int bufl = 1 << 15;
	char buf[bufl], *s = buf, *t = buf;
	inline int fetch() {
		if (s == t) { t = (s = buf) + fread(buf, 1, bufl, stdin); if (s == t) return EOF; }
		return *s++;
	}
	inline int read() {
		int a = 0, b = 1, c = fetch();
		while (!isdigit(c))b ^= c == '-', c = fetch();
		while (isdigit(c)) a = a * 10 + c - 48, c = fetch();
		return b ? a : -a;
	}
}
using GTR::read;
void fil() {
	freopen("kth.in","r",stdin);
	freopen("kth.out","w",stdout);
}
//struct Treap{
//	int ls,rs,val,key,fa; 
//};
//Treap t[N];
const int N=1e7+100;
stack<int> st;
vector<int> nxt[N];
int a[N],f[8][N];
int n,lim,tp;
void work1() {
	a[0]=(1e9+10);
	for(int L=1;L<=lim;L++) {
		while(!st.empty()) st.pop();
		st.push(0); 
		stack<int>b;
		for(int i=1;i<=n;i++) {
			for(int j=0;j<nxt[i].size();j++) {
				int y=nxt[i][j];
				while(!st.empty()&&a[st.top()]<a[y]){
					int x=st.top();
					b.push(x);
					st.pop();
				}
				f[L][y]=st.top();
				while(!b.empty()) {
					st.push(b.top());
					b.pop();
				}
			}
			while(!st.empty()&&a[st.top()]<a[i]) {
				st.pop();
			}
			st.push(i);		
		}
		for(int i=1;i<=n;i++) nxt[i].clear();
		for(int i=1;i<=n;i++) {
			nxt[f[L][i]].push_back(i);
		}
	}
}
struct node{
	int id,val;
};
bool cmp(node a,node b){
	if(a.val==b.val) return a.id<b.id;
	return a.val<b.val;
}
signed main(){
	fil();
	n=read(),lim=read(),tp=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) nxt[i].push_back(i);
	work1();
	if(tp==0) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=lim;j++){
				printf("%lld ",f[j][i]);
			}
			printf("\n");
		}
	}else{
		int ans=0;
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=lim;j++){
				ans=(ans^(i*j*f[j][i]));
			}
		}
		cout<<ans;
	}
	
	
	return 0;
}

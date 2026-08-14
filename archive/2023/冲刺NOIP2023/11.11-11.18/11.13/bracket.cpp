#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ex_bracket2.in","r",stdin);
	freopen("bracket.out","w",stdout);
}
const int N=2500;
struct node{
	int pos,id;
};
int n,s[N];
int L[N],R[N];
int ans;
const int mod=998244353;
void dfs(int len,int sum) {
	if(len==2*n) {
		if(sum!=0) return ;
		stack<node>st;
		int cnt=0;
		for(int i=1;i<=2*n;i++) {
			if(s[i]==-1) {
				if(!st.empty()) {
					int x=st.top().pos,id=st.top().id;st.pop();
					if(i-x>=L[id]&&i-x<=R[id]) continue;
					else return ;
				}else return ;
 			}else{
 				st.push(node{i,++cnt});
			 }
		}
		ans++;
		return ;
	}
	if(sum>=1) {
		s[len+1]=-1;
		dfs(len+1,sum-1);
	}
	s[len+1]=1;
	dfs(len+1,sum+1);
} 
void work1() {
	dfs(0,0);
	cout<<ans%mod<<endl;
}
int c[N];
void work2() {
	c[0]=1,c[1]=1;
	for(int i=2;i<=n;i++) {
		for(int j=1;j<=i;j++) {
			c[i]=(c[i]+(c[j-1]*c[i-j]%mod)%mod)%mod;
		}
	}
	cout<<c[n]%mod<<endl;
}
signed main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		L[i]=read(),R[i]=read();
	} 
	if(n<=11) work1();
	else work2();
	return 0;
}



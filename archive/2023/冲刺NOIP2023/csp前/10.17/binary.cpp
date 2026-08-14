#include <bits/stdc++.h>
#pragma GCC optimize(2)
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("binary.in","r",stdin);
	freopen("binary.out","w",stdout);
}
const int N=6e5+500;
char strr[N]; 
vector<int>s[N];
int typ[N],a[N],f[N][2],g[N];
const int p=998244353,mod=998244353;
int _2;
#define ls(x) s[x][0]
#define rs(x) s[x][1]
void dfs1(int x,int fa){
	if(!s[x].size()){
//		cout<<x<<endl;
		f[x][0]=_2,f[x][1]=_2;
	}
//	if(typ[x]==-1) {
//		f[x]=1;
//	}else if(typ[x]==0){
//		f[x]=_2;
//	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];if(y==fa) continue;
		dfs1(y,x);
	}
	if(typ[x]==-2) {
		//or 
		f[x][0]=f[ls(x)][0]*f[rs(x)][0]%mod;
		f[x][1]=(1-f[x][0]+mod)%mod;
	}
	if(typ[x]==-3) {
		//^
		f[x][0]=(f[ls(x)][0]*f[rs(x)][0]%mod+f[ls(x)][1]*f[rs(x)][1]%mod)%mod;
		f[x][1]=(1-f[x][0]+mod)%mod;
	}
	if(typ[x]==-4) {
		//&
		f[x][1]=f[ls(x)][1]*f[rs(x)][1]%mod;
		f[x][0]=(1-f[x][1]+mod)%mod;
	}
}
int ksm(int a,int b){
	if(b==1) return a%p;
	int s=ksm(a,b/2)%p;
	s=s*s%p;
	if(b%2==1) s=s*a%p;
	return s%p;	
}
void dfs2(int x,int fa){
//	cout<<x<<endl;
	if(!s[x].size()) return ;
	if(typ[x]==-2) {
		//or
		g[ls(x)]=g[x]*f[rs(x)][0]%mod;
		g[rs(x)]=g[x]*f[ls(x)][0]%mod;
	}
	if(typ[x]==-3) {
		g[ls(x)]=g[x]*((f[rs(x)][1]+f[rs(x)][0])%mod)%mod;
		g[rs(x)]=g[x]*((f[ls(x)][1]+f[ls(x)][0])%mod)%mod;
	}
	if(typ[x]==-4) {
		g[ls(x)]=g[x]*f[rs(x)][1]%mod;
		g[rs(x)]=g[x]*f[ls(x)][1]%mod;
	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs2(y,x);
	}
	//g[x]:x子树内有固定，子树外的方案数，使得答案既有0也有1 
	//g[ls]=g[x]*f[rs][0] //or 
	//g[ls]=g[x]*f[rs][1] //and
	//g[ls]=g[x]*(f[rs][0]+f[rs][1])  //xor
}
stack<int>st;
signed main(){
	fil();
	int n=read(); 
	_2=ksm(2,p-2)%p;
	scanf("%s",strr+1);
	int cnt=0,tot=0;
	int nn=strlen(strr+1);
	for(int i=1;i<=strlen(strr+1);i++) {
		if(strr[i]=='(') st.push(-1);
		if(strr[i]==')') {
			vector<int>p;
			while(!st.empty()) {
				int x=st.top();st.pop();
				if(x==-1) {	
					cnt++;
					for(int j=0;j<p.size();j++) {
						if(p[j]>=1) s[cnt].push_back(p[j]);
						else typ[cnt]=p[j];
					}
					st.push(cnt);
					break;
				}
				p.push_back(x);
			}
		}
		else if(strr[i]=='x') {
			st.push(++cnt);
			a[++tot]=cnt;
		}else{
			if(strr[i]=='|') st.push(-2);
			if(strr[i]=='^') st.push(-3);
			if(strr[i]=='&') st.push(-4);
		}
	}
	dfs1(cnt,0);
	g[cnt]=1;
	dfs2(cnt,0);
	for(int i=1;i<=n;i++) {
		printf("%lld\n",g[a[i]]);
	}
	
	return 0;
}

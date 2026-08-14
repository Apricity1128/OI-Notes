#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("escape.in","r",stdin);
	freopen("escape.out","w",stdout);
}
const int N=105,mod=1e9+7;
int f[N],dep[N];
vector<int>s[N];
struct edge{
	int to,tag,nxt;
};
void dfs0(int x,int fa){
	f[x]=fa;
	dep[x]=dep[fa]+1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs0(y,x);
	} 
}
int n,m,k;
int ksm(int a,int b){
//	if(a==0) return 1;
	if(b==0) return 1;
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s%mod;
} 
struct Route{
	int u,v;
}rou[N];
void work1(){
	int u=rou[1].u,v=rou[1].v,cnt=0;
	while(u!=v) {
		if(dep[u]<dep[v]) swap(u,v);
		u=f[u];
		cnt++;
	}
//	cout<<cnt<<endl;
//	while(v!=u) {
//		v=f[v];
//		cnt++;
//	}
	int ans1=(ksm(k,cnt)%mod-k+mod)%mod;
	int ans2=ksm(k,(n-1)-cnt)%mod;
	cout<<(ans1*ans2)%mod<<endl;
}
int vis[N];
void work2(){
	int u1=rou[1].u,v1=rou[1].v,u2=rou[2].u,v2=rou[2].v;
	int e1=0,e2=0,e=0;
	while(u1!=v1) {
		if(dep[u1]<dep[v1]) swap(u1,v1);
		vis[u1]=1;
		u1=f[u1];
		e1++;
	}
	while(u2!=v2) {
		if(dep[u2]<dep[v2]) swap(u2,v2);
		if(vis[u2]) e++;
		vis[u2]=1;
		u2=f[u2];
		e2++;
	}
	if(e==0) {
		int ans1=(ksm(k,e1)%mod-k+mod)%mod;
		int ans2=(ksm(k,e2)%mod-k+mod)%mod;
		int ans3=(ksm(k,n-1-e1-e2)%mod);
		cout<<ans1*ans2%mod*ans3%mod<<endl;
	}else{
		//case1:
		int ans1=0;
		if(e>=2) ans1=(ksm(k,e)-k+mod)%mod*(ksm(k,e1-e+e2-e)%mod)%mod;
		//case2:
//		int ans2=k*(ksm(e1-e,k)-1)%mod*(ksm(e2-e,k)-1)%mod; ???
		int ans2=k*(ksm(k,e1-e)-1)%mod*(ksm(k,e2-e)-1)%mod;
		cout<<(ans1+ans2)%mod*ksm(k,n-1-e1-e2+e)%mod<<endl;
	}
}
int col[N],t[3];
bool check() {
	for(int i=1;i<=m;i++) {
		t[0]=t[1]=t[2]=0;
		int u=rou[i].u,v=rou[i].v;
		while(u!=v) {
			if(dep[u]<dep[v]) swap(u,v);
			t[col[u]]=1;
			u=f[u];
		}
		if(t[0]<1||t[1]<1) {
			return false;
		}
	}
	return true;
}
int ans=0;
void dfs(int len){
	if(len==n) {
		if(check()) ans++;
		return ;
	}
	col[len+1]=0;
	dfs(len+1);
	col[len+1]=1;
	dfs(len+1);
	col[len+1]=0;
}
void work3(){
	int res=n-1,ansp=1;
	for(int i=1;i<=m;i++) {
		int u=rou[i].u,v=rou[i].v,cnt=0;
		while(u!=v) {
			if(dep[u]<dep[v]) swap(u,v);
			cnt++;
			u=f[u];
		}
		ansp=ansp*(ksm(k,cnt)-k+mod)%mod;
		res-=cnt;
	}
	if(res) ansp=ansp*ksm(k,res)%mod;
	cout<<ansp%mod<<endl;
}
void work4(){
	dfs(1);
	cout<<ans<<endl;
}
signed main(){
//	fil();
	n=read(),m=read(),k=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs0(1,0);
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		if(dep[u]>dep[v]) swap(u,v);
		rou[i]=Route{u,v};
	}
	if(m==1) {
		work1(); 
	} else if(m==2) {
		work2(); //
	} 
	else if(k==2) {
		work4(); //ok
	}else{
		work3(); //ok
	}
	return 0;
}
/*
5 2 2
1 2
1 3
2 4
2 5
4 5
3 5
*/
/*
12 1 2
1 2
2 3
2 4
1 5
5 6
5 7
6 12
7 8
8 9
8 10
7 11

12 9
*/
//1234

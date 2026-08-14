#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=5e5+500;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("finite.in","r",stdin);
	freopen("finite.out","w",stdout);
}
const int mod=1e9+7;
map<int,int> mp;
int fid(int x) {
	if(mp[x]==0) return mp[x] =(int)rand()*rand()%mod;
	else return mp[x];
} 
struct Mat{
	int a[2][2];
	Mat() {
		a[0][1]=a[1][0]=0;
		a[0][0]=a[1][1]=1; 
	} 
	int * operator [] (int x) {
		return a[x];
	}
	int hash() {
		return (((a[0][0]+mod*10)*(131*131%mod*131%mod)%mod+(a[0][1]+mod*10)%mod*(131*131)%mod)%mod+((a[1][0]+mod*10)%mod*131%mod+(a[1][1]+mod)%mod+mod)%mod)%mod;
	}
	int hash2() {
		int res=0;
		for(int i=0;i<2;i++) {
			for(int j=0;j<2;j++) {
				res=(res*31%mod+fid(a[i][j])+mod)%mod;
			}
		}
		return res;
	}
	void print() {
			for(int i=0;i<2;i++) {
			for(int j=0;j<2;j++) {
				cout<<a[i][j]<<" ";
			}
			cout<<endl;
		}
	}
	Mat operator * (Mat b) {
		Mat c;c[0][0]=c[1][1]=0;
		for(int i=0;i<2;i++) {
			for(int j=0;j<2;j++) {
				for(int k=0;k<2;k++)
					c.a[i][j]+=(a[i][k]*b.a[k][j]);
			}
		}
		return c;
	}
}_a,_b,_c,_d;
set<int>st,st2;
int n,a,b,c,d,u,v;
void dfs(int x,Mat t) {
	st.insert(t.hash());
	if(x>=a) dfs(x-a,t*_a);
	if(x>=b) dfs(x-b,t*_b);
	if(x>=c) dfs(x-c,t*_c);
	if(x>=d) dfs(x-d,t*_d); 
}
void work() {
	st.clear();
	n=read(),a=read(),b=read(),c=read(),d=read(),u=read(),v=read();
	_a[0][1]=u,_b[0][1]=-u,_c[1][0]=v,_d[1][0]=-v;
	Mat t; 
	if(n<=12) {
		dfs(n,t);
		printf("%lld\n",st.size()%mod);
	} 
}
signed main() {
	fil();
	int T=read();while(T--)work();
	return 0; 
}


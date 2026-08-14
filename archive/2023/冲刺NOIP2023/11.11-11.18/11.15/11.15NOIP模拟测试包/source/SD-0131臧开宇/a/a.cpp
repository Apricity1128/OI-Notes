#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#define N 500010
#define MOD 998244353
#define inf 0x3f3f3f3f
using namespace std;
template<typename T>
inline void read(T &x){
	int f=1;x=0;
	char cc=getchar();
	while(cc<'0'||cc>'9'){if(cc=='-')f=0;cc=getchar();}
	while(cc>='0'&&cc<='9'){x=(x<<3)+(x<<1)+(cc^48);cc=getchar();}
	if(!f)x=-x; 
}
int n,s,m,t;
long long k,a[N],b[N];
int main(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
	read(n),read(s),read(m),read(k);
	for(int i=1;i<=n;i++)read(a[i]),b[i]=a[i];
	for(t=1;;t++){
		swap(b[s],b[m]);
		for(int i=1;i<=n;i++)b[i-1]=b[i];
		b[n]=b[0];
		bool flag=1;
		for(int i=1;i<=n;i++)flag&=(a[i]==b[i]);
		if(flag)break;
	}
	k%=t;
	while(k--){
		swap(a[s],a[m]);
		for(int i=1;i<=n;i++)a[i-1]=a[i];
		a[n]=a[0];
	}
	for(int i=1;i<=n;i++)printf("%lld ",a[i]);
	return 0;
}

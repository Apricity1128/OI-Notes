#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#define N 4010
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
int n,a[N];
long long f[N][N],ans;
int main(){
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
	read(n);
	for(int i=1;i<=n;i++)read(a[i]),a[i+n]=a[i];
	for(int i=1;i<=n+n;i++)f[i][i]=a[i];
	for(int len=2;len<=n;len++){
		for(int i=1;i+len-1<=n+n;i++){
			int j=i+len-1;
			if(len&1)f[i][j]=max(a[i]+f[i+1][j],a[j]+f[i][j-1]);
			else{
				if(a[i]>a[j+1])f[i][j]=max(f[i][j],a[i+1]+f[i+2][j]);
				if(a[j]>a[i-1])f[i][j]=max(f[i][j],a[j-1]+f[i][j-2]);
			}
			ans=max(ans,f[i][j]);
		}
	}
	for(int i=1;i<=n;i++)ans=max(ans,f[i][i+n-1]);
	printf("%lld",ans);
	return 0;
}


#include <bits/stdc++.h>
using namespace std;
#define hh putchar('\n')
#define int long long
namespace quickread{
	inline int read(){
		int x=0,f=1;char ch=getchar();
		while (ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
		while (ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+ch-'0';ch=getchar();}
		return x*f;
	}
	inline void write(int x){
	    if(x<0){putchar('-');x=-x;}
	    if(x>9)write(x/10);
	    putchar(x%10+'0');
	}
}
using namespace quickread;
const int N=1e6+10,inf=1;
int n,lg[N],f=0;
int solve(int x,int k){
	int ans=(x-1)*x/2;
	ans+=x*(lg[k]-1);
	return ans;
 }
int binary_search(int l,int r,int k){
	while(l+1<r){
		int mid=l+(r-l+1)/2;
		int x=solve(mid,k);
		if(x<=n) l=mid;
		else r=mid;
	}
	return l;
}
signed main(){
	int n=read();
	lg2[0]=1;
	for(int i=1;i<=61;i++) lg[i]=lg[i-1]*2;
	for(int k=0;k<=61;k++){
		int r1=sqrt(n*2),r2=n/max(inf,lg[k]-1);
		int ans=binary_search(0,min(r1,r2)+2,k);
		if(solve(ans,k)==n&&ans&1)  f=1,write(ans*lg[k]),hh;
	}
	if(!f) write(-1);
	return 0;
}

#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int x=0,y=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')y=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*y;
}
const int N=100005;
int n,k;
int a[N],pos[N];
signed main(){
	freopen("mid.in","r",stdin);
	freopen("mid.out","w",stdout);
	n=read();
	for(int i=1;i<=n;i++)a[i]=read();
	sort(a+1,a+1+n);
	for(int i=n;i>=1;i--)pos[i]=a[i]+pos[i+1];
	k=read();
	while(k--){
		int qs=read();
		int l=1,r=n;
		while(l<=r){
			int mid=(l+r)>>1;
			if(a[mid]>qs)r=mid-1;
			else l=mid+1;
		}
		printf("%lld\n",pos[r+1]-qs*(n-r));
	}
	return 0;
}

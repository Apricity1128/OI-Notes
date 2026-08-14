#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("function.in","r",stdin);
	freopen("function.out","w",stdout);
}
const int N=1e5+500;
int a[N],b[N];
int get(int n)
{
	int res=0;
	for(int i=1;i<=n;i++)
	{
		int vs=0;
		for(int j=i;j<=n;j++) 
			if(a[i]<a[j])
				swap(a[i],a[j]),res++,vs=1;
		res+=vs;
	}
	for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	cout<<endl;
	return res;
}
void work() {
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=a[i];
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) a[j]=b[j];
		printf("%lld ",get(i));
	}
	cout<<"\n";
}
signed main(){
//	fil();
	int T=1; 
	while(T--) work();
	return 0;
}


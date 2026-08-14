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
	freopen("x.txt","r",stdin);
//	freopen("x.out","w",stdout);
}
int a[10000];
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	int l=read(),r=read(),sum=0;
	for(int i=l;i<=r;i++) sum+=a[i];
	cout<<sum<<endl; 
	return 0;
}



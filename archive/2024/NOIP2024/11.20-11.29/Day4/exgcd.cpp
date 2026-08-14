#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e6+500;
int a[N];
signed main(){
	//fil();
	int n=read(),x=read(),y=read();
	if(x+y>n+1) {
		puts("NO");return 0;
	}
	puts("YES");
	int cnt=n;
	for(int i=n-y+1;i<=n;i++) a[i]=cnt,cnt--;
	a[n-y]=x-1;
	for(int i=1;i<=x-2;i++) a[i]=i;
	for(int i=x-1;i<=n-y-1;i++) a[i]=cnt,cnt--;
	for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	
	return 0;
}

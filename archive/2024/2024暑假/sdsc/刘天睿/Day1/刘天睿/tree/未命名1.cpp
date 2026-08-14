#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1e5+500;
int a[N];
void work() {
		int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int ans=0;
	for(int i=1;i<n;i++) {
		ans=max(ans,min(a[i],a[i+1]));
		if(i>1&&(a[i-1]<=a[i])&&(a[i]<=a[i+1])) ans=max(ans,a[i]);
		if(i>1&&(a[i-1]>=a[i])&&(a[i]>=a[i+1])) ans=max(ans,a[i]);
	} 
	cout<<ans<<endl;;
}
int main() {
//	fil();
	int T=read();while(T--) work();
	return 0;
}


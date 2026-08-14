#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("permutation.in","r",stdin);
	freopen("permutation.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
#define lowbit(x) (x&-x)
void add(int x,int k) {
	
}
int n;
const int N=3e5+5;
int a[N];
int main() {
	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	for(int i=1;i<=n;i++)
	for(int i=1;i<=n;i++) {
		int ans=0,maxx=0,minn=1e9;
		for(int j=n;j>i;j--) minn=min(minn,a[j]);
		for(int j=1;j<i;j++) {
			maxx=max(maxx,a[j]);
			if(a[j]>a[i]) ans++;
			else if(a[j]<a[i]) {
				if(maxx>a[i]) ans+=2;
				else if(minn<a[j]) ans+=2;
				else if(maxx>minn) ans+=3; 
			} 
		}
		minn=1e9;
		for(int j=n;j>i;j--) {
			minn=min(minn,a[j]);
			if(a[j]<a[i]) ans++;
			else if(a[j]>a[i]) {
				if(a[i]>minn) ans+=2;
				else if(maxx>a[j]) ans+=2;
				else if(minn<maxx) ans+=3;
			} 
		}
		cout<<ans<<" ";
	} 
	return 0;
}


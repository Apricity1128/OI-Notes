#include <bits/stdc++.h>
#define ll long long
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
	freopen("force.out","w",stdout);
}
const int N=5e5+500;
int a[N],cnt,ans;
int main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		int mx=0,cnt=0;
		for(int j=1;j<i;j++) {
			if(a[j]>mx) cnt++,mx=a[j];
		}
		for(int j=i+1;j<=n;j++) {
			if(a[j]>mx) cnt++,mx=a[j];
		}
		ans=max(ans,cnt);
	}
	cout<<ans<<endl;
	return 0; 
}


#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("query.in","r",stdin);
	freopen("query.out","w",stdout);
}
int n,k;
const int N=1e5+100;
int a[N],b[N],c[N]; 
int check(int x) {
	int ans=0;
	for(int i=1;i<=n;i++) {
		int num=(x-a[i])/b[i];
		ans+=(upper_bound(c+1,c+1+n,num)-(c+1));
	}
	return ans;
}
signed main(){
//	fil();
	n=read();
	int maxa=0,maxb=0;
	for(int i=1;i<=n;i++) a[i]=read(),maxa=max(maxa,a[i]);
	for(int i=1;i<=n;i++) b[i]=read(),maxb=max(maxb,b[i]);
	for(int i=1;i<=n;i++) c[i]=read();
	k=read();
//	cout<<k<<endl;
	sort(c+1,c+1+n); 
	int L=0,R=maxa+maxb*c[n],mid=0,ans=0;
	while(L<=R) {
		mid=(L+R)/2;
		int x=check(mid); //多少<=mid的。 
		if(x==k) {
			if(check(mid-1)<k) {
				ans=mid;
				break;
			}else{
				R=mid-1;
			}
		}else if(x<k){ 
			L=mid+1;
		}else {
			R=mid-1;
		}
	}
	cout<<ans<<endl;
	return 0;
}


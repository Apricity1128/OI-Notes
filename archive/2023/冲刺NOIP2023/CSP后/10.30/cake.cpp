#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
}
const int N=1e5+500;
//断环为链 数组开2倍 
int sum[N],a[N],n;
bool check(int x,int y) {
	//first cut [x,y]
	int t=sum[y]-sum[x-1];
	//your 2 answers must over t 
	int l=y+1,r=n+x-1,mid=0,ans=0;
	while(l<=r) {
		mid=l+r>>1;
		if(sum[mid]-sum[y]>=t) {
			ans=mid;
			r=mid-1;
		}else{
			l=mid+1;
		}
	}
	cout<<x<<" "<<y<<" "<<t<<" "<<mid<<" "<<n+x-1<<" "<<sum[mid]-sum[y]<<endl;
	if(sum[mid]-sum[y]<t) return 0;
	if(sum[n+x-1]-sum[mid]>=t) return 1;
	else return 0;
}
int main(){
	//fil();
	n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
		sum[i]=sum[i-1]+a[i];
	}
	for(int i=n+1;i<=2*n;i++) a[i]=a[i-n],sum[i]=sum[i-1]+a[i];
	int res=0;
	for(int i=1;i<=n;i++) {
		int l=i,r=n+i-1,mid=0,ans=0;
		while(l<=r) {
			mid=l+r>>1;
			if(check(i,mid)) {
				l=mid+1;
				ans=mid;
			}else{
				r=mid-1;
			}
		}
		res=max(res,sum[ans]-sum[i-1]);
	}
	cout<<res<<endl;
	return 0;
}



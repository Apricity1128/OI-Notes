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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=5e5+5;

int a[N],b[N],c[N],sum[N],tt[N];
int n;
int solve1(int i) {
	int l=1,r=i-1,res=0,mid;
	while(l<=r) {
		mid=l+r>>1;
		if(sum[i-1]-sum[mid-1]>a[i]) {
			res=mid;
			l=mid+1;
		}else{
			r=mid-1;
		} 
	}
	if(res==0) {
		return N;
	}
	if(c[res]!=c[i-1]) {
		return i-res+1;
	}else{
		if(c[res]-1<=0) return N;
		else return i-(c[res]-1)+1;
	}
}
int solve2(int i) {
	int l=i+1,r=n,res=0,mid;
	while(l<=r) {
		mid=l+r>>1;
		if(sum[mid]-sum[i]>a[i]) {
			res=mid;
			r=mid-1;
		}else{
			l=mid+1;
		} 
	}
	if(res==0) {
		return N;
	}
	if(c[res]!=c[i+1]) {
		return res-i+1;
	}else{
		if(tt[b[res]+1]==0) return N;
		else return tt[b[res]+1]-i+1;
	}
}
void work() {
	n=read();
	for(int i=1;i<=n+10;i++) a[i]=0,sum[i]=0,c[i]=0,tt[i]=0,b[i]=0;
	for(int i=1;i<=n;i++) a[i]=read(),sum[i]=sum[i-1]+a[i];
	int cnt=0;
	for(int i=1;i<=n;i++) {
		if(a[i]!=a[i-1]) {
			tt[++cnt]=i;
			c[i]=tt[cnt];
			b[i]=cnt;
		}else{
			c[i]=tt[cnt];
			b[i]=cnt;
		}
	}
	for(int i=1;i<=n;i++) {
		if(a[i-1]>a[i]||a[i+1]>a[i]) {
			cout<<"1 ";
			continue;
		}
		int ans=min(solve1(i),solve2(i))-1;
		if(ans<=n+10) cout<<ans<<" ";
		else cout<<"-1 ";
	}
	cout<<endl;
}
signed main(){
	//fil();
	int t=read();
	while(t--) {
		work();
	}
	return 0;
} 

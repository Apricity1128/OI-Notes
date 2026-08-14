#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
const int N=350;
int n,l,r,a[N],b[N],sm1[N],sm2[N],ans;
void fil() {
	freopen("groupp.in","r",stdin);
	freopen("groupp.out","w",stdout);
}
int sb;
void work(){
	sort(a+1,a+1+n);
	reverse(a+1,a+1+n);
	ans=-1;
	if(!(l&1)) ++l;
	if(!(r&1)) --r;
	int L=(l>>1)+1,R=(r>>1)+1,now=0;
	for(int i=1;i<=n;i++){
		if(i<L) sm1[i]=a[i];
		else sm1[i]=sm1[i-L]+a[i];
		if(i<R) sm2[i]=a[i];
		else sm2[i]=sm2[i-R]+a[i];
	}
	for(int i=1;i<=n;i++){
		if(i*l<=n&&i*r>=n&&!((n-i)&1)){
			int lst=n-(n-i)/2;
			while(now+1<=i&&(now+1)*L+(i-now-1)*R>=lst) ++now;
			int tmp=sm1[now*L]+sm2[lst];
			if(lst-(i-now)*R>=0) tmp-=sm2[lst-(i-now)*R];
			ans=max(ans,tmp/i);
		}
	}
	cout<<ans<<endl;	
} 
signed main(){
	fil();
	n=read();l=read();r=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) b[i]=read(),sb+=b[i];
//	if(sb==0) {
		work();
//	}
	
	return 0; 
}

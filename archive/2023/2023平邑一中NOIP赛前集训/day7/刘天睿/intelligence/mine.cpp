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
	freopen("intelligence.in","r",stdin);
	freopen("mine.out","w",stdout);
}
const int N=1e6+100;
int h[N],sum[N];
int gcd(int x,int y){
	if(x<y) swap(x,y);
	if(x==0||y==0) return x+y;
	return gcd(y,x%y);
}
struct node{
	int val,pos;
};
vector<node>v,vp;
int n,k;
int ans=0;
signed main(){
	fil();
	n=read(),k=read();
	for(int i=1;i<=n;i++) {
		h[i]=read(),sum[i]=sum[i-1]+h[i];
	}
	for(int i=1;i<=n;i++) {
		int res=0,g=0;
		for(int j=i;j>=1;j--) {
			res+=h[j];
			g=gcd(h[j],g);
			if(i-j+1>=k) {
				ans=max(ans,res*g);
			}
		}
	}
	cout<<ans<<endl;
	
	return 0;
}


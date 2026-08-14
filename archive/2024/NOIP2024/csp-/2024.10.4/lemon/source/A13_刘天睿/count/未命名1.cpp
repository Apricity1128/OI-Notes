#include <bits/stdc++.h>
#define int __int128 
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
const int N=1e6+10,inf=1e9+7;
#define db double
db calc(db x) {
	return x*(x-1)/2.00;
}
signed main(){
//	fil();
	int n=read();vector<int>v;
	for(int i=0;i<=64;i++) {
		int U=(1ll<<i)-1,l=0,r=inf;
		if(U>n) break ;
		while(l+1<r) {
			int mid=(l+r)/2ll;
			if(calc((2*mid+1))+(2*mid+1)*U>n) r=mid;
			else l=mid;
		}
		int res=2*l+1;
		if(res*(res-1)/2ll+res*U==n) {
			v.push_back(res*(1ll<<i));
		}
	}
	if(v.size()==0) {
		puts("-1");return 0;
	}
	sort(v.begin(),v.end());
	for(int x:v) {
		long long t=x;
		cout<<t<<"\n";
	}
	return 0;
}

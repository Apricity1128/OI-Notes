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
int n,s;
const int N=1e6+500;
pii e[N];
bool check(int x) {
	int res=0,sum=0;
	vector<pii>v;
	for(int i=1;i<=n;i++) {
		if(e[i].fi>=x) {
			sum+=e[i].fi;
			res++;
		}
		else if(e[i].se<x) {
			sum+=e[i].fi;
			res--;
		}
		else {
			res++;
			v.push_back(e[i]);
		}
	}
	for(int i=0;i<v.size();i++) {
		if(res>2) {
			res-=2;
			sum+=v[i].fi;
		}else{
			sum+=x;
		}
	}
	return (res>0&&sum<=s);
}
void work() {
	n=read(),s=read();
	for(int i=1;i<=n;i++) {
		int l=read(),r=read();
		e[i]=pii(l,r);
	}
	sort(e+1,e+1+n);
	int l=1,r=1e9,res=0;
	while(l<=r) {
		int mid=(l+r)/2;
		if(check(mid)) {
			res=mid;l=mid+1;
		}else{
			r=mid-1;
		}
	}
	cout<<res<<"\n";
}
signed main(){
	//fil();
	int T=read();
	while(T--) work();
	return 0;
}



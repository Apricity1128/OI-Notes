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
//	freopen("data.in","r",stdin);
	freopen("forward5.in","w",stdout);
}
mt19937 mt(time(NULL));
signed main(){
	fil();
	int n=200,m=1.5e3,Q=100,s=114,t=145;
	cout<<n<<" "<<m<<" "<<Q<<" "<<s<<" "<<t<<"\n";
	set<pii>st;
	while(st.size()<m) {
		int u=mt()%n+1,v=mt()%n+1;
		if(u>=v) continue; 
		st.insert(pii(u,v));
	}
	for(pii x:st) {
		cout<<x.fi<<" "<<x.se<<"\n";
	}
	for(int i=1;i<=Q;i++) {
		int k=mt()%((int)1e8)+1;
		cout<<k<<endl;
	}
	return 0;
}



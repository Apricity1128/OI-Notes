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
	freopen("data.in","w",stdout);
}
mt19937 mt(time(0));
signed main(){
	fil();
	int n=30000,m=10000;
	cout<<n<<" "<<m<<"\n";
	int V=1e9+1;
	for(int i=1;i<=n;i++) cout<<mt()%V+1<<" ";
	
	return 0;
}



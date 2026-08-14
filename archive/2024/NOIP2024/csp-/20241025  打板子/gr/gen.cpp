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
const int M=800;
mt19937 mt(time(NULL));
signed main(){
	fil();
	int T=1;
	int n=1000;
	cout<<T<<"\n"<<n<<"\n";
	for(int i=1;i<=n;i++) cout<<mt()%M+1<<" ";
	return 0;
}


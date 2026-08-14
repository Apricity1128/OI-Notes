#include <bits/stdc++.h>
#define ll long long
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
mt19937 mt(time(NULL));
const int mod=998244353;
int main(){
//	fil();
	freopen("game.in","w",stdout);
	int n=3000;
	cout<<n<<endl;
	for(int i=1;i<=n;i++) {
		cout<<0<<" "<<mt()%mod<<" "<<mt()%mod<<"\n";
	}
	for(int i=1;i<=n;i++) {
		cout<<1<<" "<<mt()%mod<<" "<<mt()%mod<<"\n";
	}
	return 0;
}


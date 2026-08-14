#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
//	freopen("paper7.in","r",stdin);
	freopen("paper10.in","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
mt19937 mt(time(NULL));
int main() {
	fil();
	int n=999,m=1000;
	int T=10;
	cout<<T<<endl;
	while(T--) {
		cout<<n<<" "<<m<<endl;
		int z=mt()/3;
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				if(mt()<z) {
					cout<<-1<<" ";
				}else{
					cout<<1<<" ";
				}
			}
			cout<<"\n";
		}
	}
	return 0;
}


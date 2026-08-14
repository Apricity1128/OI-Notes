#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
//	freopen("tree.in","r",stdin);
	freopen("game.in","w",stdout);
}
int main() {
	fil();
	int T=100;
	cout<<T<<endl;
	while(T--) {
		int n=4,m=2;
		cout<<n<<" "<<m<<endl;
		for(int i=1;i<=4;i++) {
			for(int j=1;j<=4;j++) {
				cout<<i<<" "<<j<<endl;
			} 
		}
	}
	return 0;
}


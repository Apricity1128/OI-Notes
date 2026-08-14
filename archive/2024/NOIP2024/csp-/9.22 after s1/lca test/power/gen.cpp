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
//	freopen("data.in","r",stdin);
	freopen("data.in","w",stdout);
}
mt19937 mt(time(NULL));
int main(){
	fil();
	int n=10000;
	cout<<n<<endl;
	for(int i=1;i<=n;i++) {
		int k=mt()%3+1;
		cout<<k<<" ";
		for(int j=1;j<=k;j++) {
			if(mt()%2==1) cout<<2<<" ";
			else cout<<3<<" ";
		}
		cout<<endl;
	}
	return 0;
}


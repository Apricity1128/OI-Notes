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
}mt19937 mt(time(0));
void pr(int n,int m) {
		for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			cout<<mt()%100<<" ";
		}
		cout<<endl;
	}
}
int main(){
	fil();

	int n=2,m=2;
	cout<<n<<" "<<m<<endl;
	pr(n,m);pr(n,m);
	pr(n-1,m);	pr(n-1,m);
	pr(n,m-1);	pr(n,m-1);

	
	
	return 0;
}



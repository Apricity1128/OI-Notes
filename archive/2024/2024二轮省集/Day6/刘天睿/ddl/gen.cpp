#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
//	freopen("number.in","r",stdin);
	freopen("ddl.in","w",stdout);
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
	int n=10,p=1e6;
	cout<<n<<endl;
	for(int i=1;i<=n;i++) cout<<mt()%p+1<<" ";
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) cout<<1;
		cout<<endl;
	}
	
	return 0;
}


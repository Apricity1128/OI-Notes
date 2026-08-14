#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
//	freopen("number.in","r",stdin);
	freopen("tree15.in","w",stdout);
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
	int n=1e5;
	cout<<n<<endl;
	for(int i=1;i<=n;i++) {
		cout<<mt()%(1000000000)+1<<" ";
	}
	cout<<endl; 
	for(int i=2;i<=n;i++) {
		int u=1,v=u+1;
		cout<<u<<" "<<v<<"\n";
	}
	return 0;
}


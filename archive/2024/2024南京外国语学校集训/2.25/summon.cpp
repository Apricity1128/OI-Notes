#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
//	freopen("lcc.in","r",stdin);
	freopen("lcc.in","w",stdout);
}
mt19937 mt(time(0));
int f[1001110];
int main(){
	fil();
	int n=100000;
	cout<<n<<endl;
	for(int i=2;i<=n;i++) f[i]=mt()%(i-1)+1;
	for(int i=2;i<=n;i++) {
		cout<<i<<" "<<f[i]<<endl;
	}
	return 0;
}


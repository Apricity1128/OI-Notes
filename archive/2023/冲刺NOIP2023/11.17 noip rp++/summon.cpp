#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int main() {
	freopen("a.in","w",stdout);
	srand(time(0));
	int n=100000;
	cout<<n<<endl;
	for(int i=2;i<=n;i++) {
		printf("%d %d\n",i,rand()%(i-1)+1);
	}
//	cout<<endl;
	for(int i=1;i<=n;i++) {
		cout<<rand()%(n)+1<<" ";
	}
	int m=n;
	cout<<m<<endl;
	for(int i=1;i<=m;i++) cout<<i<<endl;
	return 0;
}


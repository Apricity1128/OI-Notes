#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
//	freopen("a.in","r",stdin);
	freopen("x.txt","w",stdout);
}
int main(){
	fil();
	srand(time(NULL));
	int n=10;
	cout<<n<<endl;
	for(int i=1;i<=n;i++) {
		cout<<rand()%100<<" ";
	}
	cout<<endl;
	int l=rand()%n+1,r=rand()%n+1;
	cout<<min(l,r)<<" "<<max(l,r)<<endl;
	return 0;
}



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
	cout<<1<<endl;
	int n=1e6;
	cout<<n<<endl; 
	for(int i=1;i<=n;i++)  {
		if(mt()%2==0) cout<<0;
		else cout<<1;
	}
	cout<<endl;
	for(int i=2;i<=n;i++) {
		cout<<mt()%(i-1)+1<<endl;
	}
	return 0;
}



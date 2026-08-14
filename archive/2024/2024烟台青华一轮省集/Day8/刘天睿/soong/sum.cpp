#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
//	freopen("data.in","r",stdin);
	freopen("data.in","w",stdout);
}
int main() {
	fil();
	srand(time(0));
	int T=10;
	int n=T,m=T,q=T;
	cout<<n<<" "<<m<<" "<<q<<endl;
	for(int i=1;i<n;i++) {
		int u=i,v=i+1;
		cout<<u<<" "<<v<<endl;
	}
	for(int i=1;i<=m;i++) {
		int l=rand()%n+1,r=rand()%n+1;
		int w=rand()%n+1;
		cout<<l<<" "<<r<<" "<<w<<"\n"; 
	}
	for(int i=1;i<=q;i++) {
		int u=rand()%n+1,v=rand()%n+1;
		cout<<u<<" "<<v<<endl;
	}
	return 0;
}


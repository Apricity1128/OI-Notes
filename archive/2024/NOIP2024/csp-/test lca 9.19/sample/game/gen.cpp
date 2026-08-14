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
int n=10,C=100 ,k=1;cout<<n<<" "<<C<<" "<<2<<endl;
for(int i=1;i<=n;i++) {
	int w=mt()%30+1,v=mt()%100+1;
	cout<<w<<" "<<v<<endl;
}
	return 0;
}


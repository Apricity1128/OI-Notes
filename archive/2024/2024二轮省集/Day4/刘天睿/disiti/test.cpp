#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("number.in","r",stdin);
	freopen("number.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
set<int>st[100];
int maxx(int x) {
	if(st[x].size()<=0) return -1;
	auto y=st[x].end();y--;
	return *y;
}
int main() {
//	fil();
st[1].insert(3);
cout<<maxx(1)<<endl;;
cout<<maxx(3)<<endl;
st[1].insert(5);
cout<<maxx(1)<<endl;
st[1].erase(5);
cout<<maxx(1)<<endl;
st[1].erase(3);
cout<<maxx(1)<<endl;

	return 0;
}


#include <bits/stdc++.h>
#define int long long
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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
signed main(){
//	fil();
while(1) {
	system("gen.exe");	
	
	system("force.exe");
	system("mine.exe");
	if(system("fc data.out std.out")) {
		return 0;
	}
}
	return 0;
}


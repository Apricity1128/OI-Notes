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
	freopen("zero.in","r",stdin);
	freopen("zero.out","w",stdout);
}
const int N=1e5+50;
string ans[N];
int main(){
	fil();
	
	int T=read();
	return 0;
}


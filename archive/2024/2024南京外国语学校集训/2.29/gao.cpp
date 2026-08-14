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
	freopen("gao.in","r",stdin);
	freopen("gao.out","w",stdout);
}
struct line{
	int k,b;
}l[N];
int calc(int x,int id) {
	return l[id].k*x+l[id].b;
}
int update(int p,int l,int r,)
int main(){
	//fil();
	return 0;
}


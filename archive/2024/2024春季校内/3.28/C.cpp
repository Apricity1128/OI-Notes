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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
void calc_siz(int x,int fa) {
	siz[x]=1;
	for(int y:s[x]) {
		if(y==fa||vis[y]) continue;
		calc_siz(y,x);
		if(siz[x]>n/2) {
			
		}
	}
}
void dfz(int x,)
int main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) 
	return 0;
}


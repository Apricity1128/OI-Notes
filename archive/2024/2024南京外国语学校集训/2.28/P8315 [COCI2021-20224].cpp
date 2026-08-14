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
int n,m,k;
int main(){
	//fil();
	n=read(),m=read(),k=read();
	for(int i=1;i,n;i++) {
		int a=read(),b=read();
		s[a].push_back(b);s[b].push_back(a);
	}
	for(int i=1;i<=m;i++) {
		
	}
	return 0;
}


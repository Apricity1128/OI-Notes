#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,l,r;
void fil(){
	freopen("ex_group2.in","r",stdin);
	freopen("group.out","w",stdout);
}
const int N=1e6+100;
int a[N];
int main(){
	fil();
	n=read(),l=read(),r=read();
	for(int i=1;i<=n;i++) a[i]=read();
	while(1){
		
	}
	return 0;
}


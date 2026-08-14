#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,m;
int main(){
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		id[i]=read();
	}
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),l=read();
		s[u].push_back(node{v,l});
		s[v].push_back(node{})
	}
	for(int i=1;i<=n;i++) {
		
	}
	return 0;
}


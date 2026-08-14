#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1500;
int t[N];
int main() {
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		int v=read();
		for(int j=1,x;j<=v;j++) x=read(),t[x]++;
	} 
	for(int i=1;i<=100;i++) {
		if(t[i]==n) cout<<i<<" ";
	}
	return 0;
}


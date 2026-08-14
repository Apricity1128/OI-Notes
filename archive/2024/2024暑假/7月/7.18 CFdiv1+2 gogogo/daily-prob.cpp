#include <bits/stdc++.h>
#define ll long long
#define db if(0)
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
int main(){
	//fil();
	n=read();
	for(int i=1;i<=n;i++) x[i]=read();
	sort(x+1,x+1+n);
	for(int i=1;i<=k;i++) {
		s[i]+=i*(x[i]-x[i-1]);
		res+=s[i];
	}
	pos=k;
	for(int i=k+1;i<=n;i++) {
		res-=
	}
	return 0;
}


#include <bits/stdc++.h>
#define ll long long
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
int q1[N],q2[N];
int main(){
//	fil();
	k=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int h1=1,t1=0,h2=1,t2=0;
	//h1:up h2:down
	q1[++t1]=0;
	q2[++t2]=2e9+10;
	for(int i=1;i<=n;i++) {
		while(h1<=t1&&q[t1]>q[])
	}
	return 0;
}


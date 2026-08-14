#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
map<int,int>pre;
int sum[300000]; 
void fil() {
	freopen("fight.in","r",stdin);
	freopen("fight.out","w",stdout);
}
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
	    int a=read();
	    int x=i-pre[a],y=n-i+1;
	    if(x>y) swap(x,y);
	    sum[1]++,sum[x+1]--,sum[y+1]--,sum[x+y+1]++;
	    pre[a]=i;
	}
	for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
	for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
	for(int i=1;i<=n;i++) printf("%d ",sum[i]);
	return 0;
}


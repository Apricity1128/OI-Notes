#include <bits/stdc++.h>
using namespace std;
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
const int N=2e5+100;
char a[N];
void fil(){
	freopen("game.in","r",stdin);
	freopen("game.out","w",stdout);
}
int main(){
	fil();
	int T=read();
while(T--){
	int n=read(),m=read(),k=read();
	for(int i=1;i<=k;i++) scanf("%c",&a[i]);
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
	}
	int x=m-(n-1)+1;
	if(a[(x-1)%k+1]=='P') printf("G\n");
	else printf("P\n");
}
	return 0;
}

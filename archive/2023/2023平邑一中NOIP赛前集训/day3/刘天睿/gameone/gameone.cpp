#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("gameone.in","r",stdin);
	freopen("gameone.out","w",stdout);
}
const int N=1010;
char s[N][N];
bool b[N][N];
int main(){
	fil();
	int T=read();
	while(T--) {
	int n=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",s[i]+1);
		for(int j=1;j<=n;j++) b[i][j]=bool(s[i][j]=='1');
	}
	int tag=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) {
			for(int x=1;x<=n;x++) {
				for(int y=1;y<=n;y++) {
					if((i==x&&y==j)) continue;
					if(b[i][j]==1) {
						if(b[i][y]==0&&b[x][j]==0&&b[x][y]==1) {
							tag=1;
							break;
						}	
					}else{
						if(b[i][y]==1&&b[x][j]==1&&b[x][y]==0) {
							tag=1;
							break;
						}	
					}
				}
				if(tag) break;
			}
			if(tag) break;
		}
		if(tag) break;
	}
	if(tag) {
		printf("No\n");
	}else{
		printf("Yes\n");
	}	
	}
	
	return 0;
}


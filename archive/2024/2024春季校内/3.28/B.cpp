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
const int N=27; 
int a[N][N];
//void gos() {
//	int gb=0;
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=n;j++) {
//			
//		}
//	}
//}

void dfs(int len,int pre) {
	if(!sur[s1[len]]) {
		if(sur[s2[len]]&&sur[s3[len]]) {
			sur[s1[len]]=sur[s3[len]]-sur[s1[len]];
			
		}
		for(int i=1;i<=n;i++) {
			if(!vis[i]) {
				sur[s1[len]]=i;
			}
		}
	}
}
char s1[N+2],s2[N+2],s3[N+2];
int main(){
	//fil();
	int n=read();
	cin>>(s1+1);
	cin>>(s2+1);
	cin>>(s3+1);
	for(int i=1;i<=n;i++) {
		
	}
//	for(int i=1;i<=n;i++)` a[i]=read();
	return 0;
}


#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=5050;
char a[N][N];
int main(){
	int n=read(),m=read();
	if(n%2==1) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				if(j%2==1) putchar('(');
				else putchar(')');
			}
			putchar('\n');
		}
	}else if(m%2==1) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				if(i%2==1) putchar('(');
				else putchar(')');
			}
			putchar('\n');
		}
	}else {
		if(n>m){
			for(int i=1;i<=n;i++){
				for(int j=1;j<=m;j++) {
					if(i%2==1) {
						if(j<=m/2) putchar('(');
						else putchar(')');
					} 
					else 
						if(j%2==1) putchar('(');
						else putchar(')');
				}
			putchar('2\n');

			}	
		}
		if(n<=m) {
			for(int j=1;j<=m;j++) {
				for(int i=1;i<=n;i++){
					if(j%2==1) {
						if(i<=n/2) a[i][j]='(';
						else a[i][j]=')';
					}else{
						if(i%2==1) a[i][j]='(';
						else a[i][j]=')';
					}
				}
			}
			for(int i=1;i<=n;i++) {
				for(int j=1;j<=m;j++) {
					putchar(a[i][j]);
				}
				putchar('\n');
			}	
		}
	}
	
	return 0;
}
/*
.((((.
(()())
()()()
(()())
()()()
.)))).
*/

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
int a[10][10];
int main(){
//	fil();
	int n=5;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) a[i][j]=read();
	} 
	int ans1=1,ans2=1;
	for(int i=1;i<=n;i++) {
		ans1&=a[i][i];
		ans2&=a[i][n-i+1];
	}
	if(ans1||ans2) return puts("Yes"),0;
	for(int i=1;i<=n;i++) {
		int ans=1;
		for(int j=1;j<=n;j++) {
			ans&=a[i][j];
		}
		if(ans) return puts("Yes"),0;
	}
	for(int i=1;i<=n;i++) {
		int ans=1;
		for(int j=1;j<=n;j++) {
			ans&=a[j][i];
		}
		if(ans) return puts("Yes"),0;
	}
	puts("No");
	return 0;
}


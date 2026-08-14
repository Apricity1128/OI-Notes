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
	freopen("little.in","r",stdin);
	freopen("little.out","w",stdout);
}
const int N=2e5+500;
char s[N];

void work() {
	int n=read(),m=read();
	scanf("%s",s+1);	
	for(int i=1;i<=n;i++) {
		if(s[i]=='a') {
			
		}
	}
}
int main() {
//	fil();
	int T=read();
	while(T--) work(); 
	return 0;
}


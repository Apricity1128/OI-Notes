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
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
}
int main(){
//	fil();
	int q=read();
	for(int i=1;i<=q;i++) {
		int x=read(),y=read();
	}
	
		
	return 0;
}



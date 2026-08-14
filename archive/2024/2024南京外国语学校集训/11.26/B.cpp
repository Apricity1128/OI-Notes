#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}

int main(){
	//fil();
	int T=read();
	while(T--){
		int a=read(),b=read(),c=read();
		if((max(b,c)-min(b,c))%2==0) printf("1 ");
		else printf("0 ");
		
		if((max(a,c)-min(a,c))%2==0) printf("1 ");
		else printf("0 ");
		
		if((max(b,a)-min(b,a))%2==0) printf("1 ");
		else printf("0 ");	
		printf("\n");	
	} 
	return 0;
}


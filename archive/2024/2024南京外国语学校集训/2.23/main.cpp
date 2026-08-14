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

int main(){
//	fil();
	for(int i=1;i<=100000;i++) {
		system("summon.exe");
		system("stdd.exe");
		system("phi.exe");
		if(system("fc zote.out data.out")) {
			printf("Wa on test%d\n",i);
			return 0;
		}else{
			printf("AC on test%d\n",i);
		}
	}
	return 0;
}


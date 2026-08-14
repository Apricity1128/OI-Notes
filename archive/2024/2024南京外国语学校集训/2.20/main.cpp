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
	//fil();
	for(int i=1;i<=100;i++) {
		system("summon.exe");
		system("P4192.exe");
		system("std.exe");
		if(system("fc data.out std.out")) {
			printf("Wa %d\n",i);
			break;
		}else{
			printf("AC %d\n",i);
		}
	}
	return 0;
}


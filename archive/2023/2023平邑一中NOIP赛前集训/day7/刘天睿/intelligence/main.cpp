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
	freopen("kitty.in","r",stdin);
	freopen("kitty.out","w",stdout);
}
int main(){
//	fil();
	int tot=0;
	while(1) {
		system("summon.exe");
		system("mine.exe");
		system("intelligence.exe");
		if(system("fc intelligence.out mine.out")) {
			printf("Wa\n");
			break;
		}else{
			printf("AC %d\n",++tot);
		}
	}
	return 0;
}


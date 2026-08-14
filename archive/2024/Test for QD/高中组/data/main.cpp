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
int main(){
	//fil();
	int cnt=0;
	while(1) {
		cout<<++cnt<<"\n";
		system("gen.exe");system("permutation.exe");system("force.exe");
		if(system("fc permutation.out force.out")) {
			printf("WA");
			return 0;
		}
		else{
			puts("Pass");
		}
	}
	return 0;
}


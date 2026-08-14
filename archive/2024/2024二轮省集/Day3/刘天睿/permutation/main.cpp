#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
//	freopen("permutation01.in","r",stdin);
	freopen("permutation01.in","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
mt19937 mt(time(NULL));
int main() {
	int cnt=0;
	while(1) {
		cout<<++cnt<<endl;
		system("permutation_gen.exe");
		system("permutation.exe");system("force.exe");
		if(system("fc permutation.out baoli.out")) {
			puts("WA");return 0;
		}
	}
	
	return 0;
}


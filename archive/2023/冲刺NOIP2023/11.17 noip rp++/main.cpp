#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int main() {
	int cnt=0;
	while(1) {
		system("summon.exe");
		system("u-dsu.exe");
		system("u-seg.exe");
		if(system("fc dsu.out seg.out")) {
			cout<<"WA";
			return 0;
		}else{
			cout<<"AC"<<++cnt<<"\n"<<endl;
		} 
	}	
	return 0;
}


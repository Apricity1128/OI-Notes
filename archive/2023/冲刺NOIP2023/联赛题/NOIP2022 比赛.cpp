#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
struct SEG{
	int s1[N*4],s2[N*4],s3[N*4],ms1[N*4],ms2[N*4],ms3[N*4];
	void push_down() {
		
	}
};
int main(){

	return 0;
}


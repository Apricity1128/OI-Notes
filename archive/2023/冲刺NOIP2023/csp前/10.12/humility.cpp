#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("humility.in","r",stdin);
	freopen("humility.out","w",stdout);
}
int main(){
//	fil();
	int t=read();
while(t--){
	int x=read(),k=read();
	if(x==10) {
		cout<<"1 1\n";
		continue;
	}
	if(k==1) {
		if(x==1) {
			cout<<"1 0\n";
			continue;
		}else if(x<10){
			cout<<"1 "<<10-x+1<<endl;
			continue;
		}
	}
}
	return 0;
}


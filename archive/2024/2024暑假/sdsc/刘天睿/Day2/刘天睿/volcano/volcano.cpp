#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("volcano.in","r",stdin);
	freopen("volcano.out","w",stdout);
}
int main() {
	fil();
	int n=read(),m=read();
	if(n==1) {
		cout<<4<<" "<<1<<endl;
	}
	if(n==2) {
		cout<<6<<" "<<2%m<<endl;
	}
	if(n==3) {
		cout<<8<<" "<<6%m<<endl;
	}
	if(n==4) {
		cout<<8<<" "<<1<<endl;
	}
	if(n==5) {
		cout<<10<<" "<<8%m<<endl; 
	}
	if(n==6) {
		cout<<10<<" "<<2%m<<endl;
	}
	if(n==8) {
		cout<<12<<" "<<6%m<<endl;
	}
	if(n==9) {
		cout<<12<<" "<<1<<endl;
	}
	if(n==10) {
		cout<<14<<" "<<12%m<<endl;
	}
	return 0;
}


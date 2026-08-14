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
//	fil();
	string a,b,c,d;
	cin>>a;
	cin>>b;
	c=a,d=b;
	for(int i=0;i<a.size();i++) if(a[i]>='a') a[i]='A'+(a[i]-'a');
	for(int i=0;i<b.size();i++) if(b[i]>='a') b[i]='A'+(b[i]-'a');
	int tag1=0,tag2=0;
	for(int i=0;i<a.size()-3;i++) {
		if(a[i]=='R'&&a[i+1]=='I'&&a[i+2]=='O'&&a[i+3]=='I'){
			tag1=1;
		}
	}
	for(int i=0;i<b.size()-3;i++) {
		if(b[i]=='R'&&b[i+1]=='I'&&b[i+2]=='O'&&b[i+3]=='I'){
			tag2=1;
		}
	}	
	if(tag1&&tag2) {
		puts("Either is ok!");
	}
	else if(tag1) {
		cout<<c;puts(" for sure!");
	}else if(tag2) {
		cout<<d;puts(" for sure!");
	}else{
		puts("Try again!");
	}
	return 0;
}


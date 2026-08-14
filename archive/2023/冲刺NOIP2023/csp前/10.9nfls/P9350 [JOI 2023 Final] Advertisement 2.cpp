#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
struct node{
	int x,y;
}a[600000];
bool cmp(node a,node b){
	if(a.y==b.y) return a.x<b.x;
	return a.y>b.y;
}
int main(){
	int n=read();
	for(int i=1;i<=n;i++) {
		int pos=read(),val=read();
		a[i]=node{pos-val,pos+val};
	} 
	sort(a+1,a+1+n,cmp);
	int fgx=0x3f3f3f3f,cnt=0;
	for(int i=1;i<=n;i++) {
		if(fgx<=a[i].x) continue;
		else {
			cnt++;
			fgx=a[i].x;
		}
	}
	cout<<cnt;
	return 0;
}


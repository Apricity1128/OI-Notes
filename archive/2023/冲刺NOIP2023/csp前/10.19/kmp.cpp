#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
int l1,l2;
const int N=1e6+100;
char s[N],p[N];
int border[N];
void getborder() {
	for(int i=1;i<=l2;i++) {
		int j=border[i-1];
		if(p[j+1]==p[i]) {
			border[i]=border[i-1]+1;
		}else{
			while(j&&p[j+1]!=p[i]) {
				j=border[j];
			}	
			if(j)border[i]=j+1;
			else border[i]=0;
		}
	}
	
}
void kmp() {
	getborder();
	for(int i=1;i<=l2;i++) {
		 cout<<border[i]<<" ";
	}
}
int main(){
	//fil();
	scanf("%s%s",s+1,p+1);
	l1=strlen(s+1),l2=strlen(p+1);
	kmp();
	
	return 0;
}


#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("cover.in","r",stdin);
	freopen("cover.out","w",stdout);
}
struct node{
	int x,y,h,w;
};
void work1(int n,int m,int a,int b) {
	vector<node>s;
	for(int i=1;i<=n;i++) {
		if(a==i&&i<=b&&b<=n-i+1) {
			if(b==i) {
				
			}
			else if(b==n-i+1) {
				
			}
			else{
				s.push_back(node{i,i,n-2*i+1,n-2*i+1});
//				s.push_back(node{n-i+1,n-i+1,})
			}
		}
		else if(b==i) {
			
		}
	}
}
int main(){
	fil();
	while(1){		
		
	};
	int T=read();
while(T--) {
	int n=read(),m=read(),a=read(),b=read();
	if(n==m) {
		work1(n,m,a,b);
	}
	else if(min(n,m)==2){
//		work2(n,m,a,b);
	}
	
}
	
	
	return 0;
}


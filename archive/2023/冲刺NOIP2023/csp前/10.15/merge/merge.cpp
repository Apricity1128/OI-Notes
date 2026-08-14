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
	freopen("merge.in","r",stdin);
	freopen("merge.out","w",stdout);
}
const int N=550;
struct node{
	int l,mid,r;
}c[N];
vector<node>s[N];
int a[N];
int main(){
	//fil();
int t=read();
while(t--) {
	

	int n=read(),cnt=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	for(int i=1;i<=n;i++) {
		for(int j=i+1;j<=n;j++) {
			for(int k=j+1;k<=n;k++) {
				c[++cnt]=node{i,j,k};
			}
		}
	}
	if(n==1) {
		cout<<"Huoyu\n0\n";
	}
	if(n==2) {
		puts("Shuiniao");
	}
	if(n==3) {
		if(a[1]^a[2]==a[3]) {
			cout<<"Huoyu\n1\n";
			cout<<"1 2 3\n";
		}else{
			puts("Shuiniao");
		}
	}
	if(n==4) {
		int tag=0;
		for(int i=2;i<n;i++) {
			if(a[i]==(a[1]^a[4])) {
				cout<<"Huoyu\n1\n";
				printf("1 %d 4\n",i);
				tag=1;
				break;
			}
		}
		if(!tag) puts("Shuiniao");
	}
	if(n==5) {
		for()
		if((a[1]^a[2])==a[3]) {
			if((a[4]^a[5])==a[3]) {
				
			}
		}
		if((a[2]^a[3])==a[4]) {
			if((a[1]^a[5])==a[4]) {
				
			}
		}
		if((a[3]^a[4])==a[5]) {
			
		}
		
	}
}
	return 0;
}


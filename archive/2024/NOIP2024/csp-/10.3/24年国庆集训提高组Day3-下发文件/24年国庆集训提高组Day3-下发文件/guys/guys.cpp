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
	int n=read();
	for(int p=1;p<=60;p++) {
		int k=(1<<p-1);
		double l=0,r=(1e18),res=-1;
		//
		while(l<=r) {
			double mid=(l+r)/2ll;
			if(calc(mid)<0&&calc(mid)) {
				
			} else{
				
			}
		}
	} 
	return 0;
}


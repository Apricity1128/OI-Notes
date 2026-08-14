#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
void FWT(int *f,int n,int coef) {
	for(int k=1;k<1<<n;k<<=1) {
		for(int i=0;i< 1<<n;i+= k<<1) {
			for(int )
		}
	}
}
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
	//fil();
	return 0;
}


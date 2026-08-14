#include <bits/stdc++.h>
#define int long long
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
void work() {
	int m=600000000000000019;
	cout<<"? "<<m<<endl;
	int t=read();if(t==-1) exit(0);
	int c=m-t;
	cout<<"? "<<m-t-1<<endl;
	int p=read();if(p==-1) exit(0) ;
	int d=(m-t-1)-p;
	cout<<"! "<<c-d<<endl;
}
signed main(){
//	fil();
	int T=read();
	while(T--) {
		work();
	}
	return 0;
}


#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("zote.in","w",stdout);
}
mt19937 mt(time(0));
int main(){
	fil();
	int n=4;
	cout<<n<<endl;
	for(int i=1;i<=n;i++) {
		if(mt()%2==1) {
			printf("1 ");
		}else{
			cout<<mt()%(998244352)+1<<" ";
		}
	}
	cout<<endl;
	return 0;
}


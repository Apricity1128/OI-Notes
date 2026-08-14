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
	freopen("data.in","w",stdout);
}
mt19937 mt(time(0));
int main(){
	fil();
	int n=19198;
	cout<<n<<endl;
	for(int i=1;i<=n;i++) {
		cout<<(int)mt()%11111*(mt()%2==0?-1:1)+1<<" ";
	}
	cout<<endl;
	int m=11145;
	cout<<m<<endl;
	for(int i=1;i<=m;i++) {
		int op=mt()%2;
		cout<<op<<" ";
		int x=mt()%(n-1)+1,y=mt()%(n-1)+1,k=(int)mt()%0112154*(mt()%2?-1:1)+1;
		if(x>y) swap(x,y);
		if(op==1) cout<<x<<" "<<y<<endl;
		else cout<<x<<" "<<y<<" "<<k<<endl;
	}
	return 0;
}


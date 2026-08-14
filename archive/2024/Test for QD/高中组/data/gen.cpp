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
//	freopen("data.in","r",stdin);
	freopen("permutation.in","w",stdout);
}
mt19937 mt(time(NULL));
int main(){
	fil();
	int T=1000;
	cout<<T<<endl;
	int B=31;
	for(int i=1;i<=T;i++) {
		int a=mt()%(B)+1,b=mt()%B+1,c=mt()%B+1,d=mt()%B+1;
		if(a>b) swap(a,b);
		if(c>d) swap(c,d);
		cout<<a<<" "<<b<<" "<<c<<" "<<d<<"\n";
	}
	return 0;
}


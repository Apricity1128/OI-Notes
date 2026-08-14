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
	freopen("photo.in","w",stdout);
}
mt19937 mt(time(NULL));
int a[300000];
int main(){
	fil();
	int n=200000,m=974,k=200000;
	cout<<n<<" "<<m<<" "<<k<<endl; 
	for(int i=1;i<=n;i++) {
		a[i]=mt()%m+1;printf("%d ",a[i]);
//		cout<<a[i]<<"\n";
	}
	
	return 0;
}


#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tree.in","r",stdin);
	freopen("tree.out","w",stdout);
}
mt19937 mt(time(0));
const int N=1e5+100;
int a[N];
int main() {
	fil();
	int n=1e5;
	for(int i=1;i<=n;i++) a[i]=mt()%(n)+1;
	for(int i=1;i<=a[1];i++) {
		int sum=i;
		cout<<i<<endl;
		for(int j=2;j<=n;j++) {
			sum=sum%a[j];
			if(sum<=100) {
				cout<<j<<endl; break;
			}
//			cout<<sum<<" ";
		}
		cout<<endl;
	} 
	return 0;
}


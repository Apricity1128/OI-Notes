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
mt19937 mt(time(NULL));
int main(){
//	fil();
	freopen("a.in","w",stdout);
	int n=2e5;
	cout<<n<<endl;
//	for(int i=1;i<=n;i++) a[i]=
	for(int i=1;i<=n;i++) cout<<mt()/10<<" ";
	vector<int>p(n);
	for(int i=1;i<=n;i++) p[i-1]=i;
	random_shuffle(p.begin(),p.end());
	for(int i=0;i<n;i++) cout<<p[i]<<" ";
	int m=2e5;
	cout<<m<<endl;
	for(int i=1;i<=m;i++) {
		int typ=mt()%3+1,l=mt()%n+1,r=mt()%n+1;
		if(l>r) swap(l,r);
		cout<<typ<<" "<<l<<" "<<r<<"\n";
	}
	
	return 0;
}


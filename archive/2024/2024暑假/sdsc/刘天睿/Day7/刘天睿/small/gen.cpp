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
//	freopen("tree.in","r",stdin);
	freopen("small.in","w",stdout);
}
int a[1000];
mt19937 mt(time(NULL));
int main() {
	fil();
	int T=100;
	cout<<T<<endl;
	int n=5,k=3;
	vector<int>p;
	for(int i=1;i<=n;i++) p.push_back(i);
	for(int t=1;t<=T;t++) {
		random_shuffle(p.begin(),p.end());
		cout<<n<<" "<<k<<endl;
		for(int i=1;i<=n-k+1;i++) {
			int sum=0;
			for(int j=i;j<=i+k-1;j++) {
				sum+=p[j-1];
			}
			cout<<sum<<" ";
		} 
		cout<<endl;
	}
	return 0;
}


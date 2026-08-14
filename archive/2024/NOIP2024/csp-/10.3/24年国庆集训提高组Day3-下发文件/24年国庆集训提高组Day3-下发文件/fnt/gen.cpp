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
	freopen("data.in","w",stdout);
}
mt19937 mt(time(NULL));
int main(){
	fil();
	int n=20000;
	int k=10;
	cout<<1<<endl<<k<<endl;
	vector<int>v;
	int p1=(n+1)/2;
	for(int i=1;i<=p1;i++) {
		v.push_back(1);
	}
	for(int i=1;i<=n-p1;i++) {
		v.push_back(0);
	}
	srand(time(NULL));
	random_shuffle(v.begin(),v.end());
	for(int x:v) cout<<(x==0?'B':'W');
	cout<<endl; 
	return 0;
}


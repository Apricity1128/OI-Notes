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
#define str string
string s;
void fil(){
//	freopen("data.in","r",stdin);
	freopen(((str)("4-")+s+(str)(".in")).c_str(),"w",stdout);
}
/*
20:n\le 2000
30 (n,k)=1
20 m\le 500
30 k,m\le n,1\le n\le 2\times 10^5
*/ 
mt19937 mt(time(NULL));
int K[5]={0,1,3,1,7};
int main(){
	s+='1';
	for(int i=1;i<=4;i++) {
		fil();
		int n=2e5,k=mt()%20+1,m=2e5;
		cout<<n<<" "<<m<<" "<<k<<endl;
		for(int i=1;i<=n;i++) {
			cout<<mt()%m+1<<" ";
		}
		cout<<endl;
		s.back()++;
	}
	
	return 0;
}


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
const int N=1000;
string s[N];
int main(){
	int n=read();
	for(int i=1;i<=n;i++) {
		cin>>s[i];
	}
	sort(s+1,s+1+n);
	cout<<endl;
	for(int i=1;i<=n;i++) {
		cout<<s[i]<<endl;
	}
	//fil();
	return 0;
}


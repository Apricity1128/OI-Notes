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
int main(){
//	fil();
	vector<int>a(10);a={1,2,5,8,12,99};
	
	cout<<*(upper_bound(a.begin(),a.end(),3,[](int val,int x) {
		return x<=val;
	}))<<endl;
	cout<<*(prev(a.end()))<<endl;
	return 0;
}


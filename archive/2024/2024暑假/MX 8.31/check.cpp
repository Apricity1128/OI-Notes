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
	freopen("data.out","r",stdin);
//	freopen("data.out","w",stdout);
}
int main(){
	fil();
	int opt=read();
	vector<int>v;
	for(int i=1;i<=opt;i++) {
		char c;cin>>c;
		int x;
		if(c=='1') x=1;
		if(c=='c') x=2;
		if(c=='+') x=3;
		if(x==1) {
			v.push_back(1);
		}
		if(x==2) {
			v.push_back(v.back());
		}
		if(x==3) {
			for(int i=0;i<v.size()-2;i++) {
				v[i]--;
			}
			v[v.size()-2]+=v.back();
			v.pop_back();
		}
//		cout<<x<<endl;
//		for(int t:v) cout<<t<<" ";
//		cout<<endl;
	}
	for(int x:v) cout<<x<<" ";
	return 0;
}


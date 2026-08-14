#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("x.in","r",stdin);
	freopen("x.out","w",stdout);
}
int main(){
	//fil();
	list<int>lis;
	lis.push_back(3);
//	auto p=lis.begin();
//	cout<<(*prev(prev(p)))<<endl;
	cout<<(*lis.end())<<endl;
	lis.insert(lis.end(),2);
	for(auto x:lis) cout<<x<<" ";
	cout<<(*lis.end());
	return 0;
}


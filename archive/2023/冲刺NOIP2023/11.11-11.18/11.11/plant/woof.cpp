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
	freopen("woof.in","r",stdin);
	freopen("woof.out","w",stdout);
}
int n,t;
const int N=4050;
set<int>s[N];
void work1() {
	srand(time(0));
	for(int i=1;i<=n;i++) {
		if(i%2==1)
		for(int j=1;j<=n;j++) {
			if(j==i) continue;
			s[i].insert(j);
		}
		else 
		for(int j=n;j>=1;j--) {
			if(j==i) continue;
			s[i].insert(j);
		}
	}
	for(int i=1;i<=n;i++) {
		printf("%d ",i);
		int x=i;
//		while(s[x].empty()) x=rand()%n+1;
		for(int j=2;j<=i;j++) {	
			auto it=s[x].begin();
			while(s[*it].size()<=1) {
				cout<<(*it)<<endl;
				it++;
			}
			auto y=(*it); 
//			cout<<y<<endl;
			printf("%d ",y);
			s[x].erase(y);
			s[y].erase(x);
			x=y;
		}
		printf("\n");
	}
}
int main(){
	//fil();
	n=read(),t=read();
	if(t<=1) work1();
	return 0;
}



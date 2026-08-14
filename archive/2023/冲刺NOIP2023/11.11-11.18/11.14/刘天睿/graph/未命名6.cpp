#include <bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=(c=='-'?-1:1);
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
//	freopen("t.in","r",stdin);
	freopen("7.in","w",stdout);
}
int fa[10000000];
int main() {
	fil();
	srand(time(0));
	int n=100;
	cout<<n<<" "<<n-1<<endl;
	for(int i=2;i<=n;i++) fa[i]=i-1;
	for(int i=2;i<=n;i++) {
		int x=rand()*rand()%i+1,y=rand()*rand()%n+1;
		if(x==1) x++;
		if(y==1) y++;
		swap(fa[i],fa[x]);
	}
	for(int i=2;i<=n;i++) {
		cout<<i<<" "<<fa[i]<<" "<<rand()%100+1<<endl;
	}
	return 0;
}


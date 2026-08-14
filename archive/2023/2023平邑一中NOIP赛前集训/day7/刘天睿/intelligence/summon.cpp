#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
//	freopen("kitty.in","r",stdin);
	freopen("intelligence.in","w",stdout);
}
int main(){
	fil();
	srand(time(0));
	int n=rand()*rand()%30000+1;
	int k=n/2;
	cout<<n<<" "<<k<<endl;
	for(int i=1;i<=n;i++) {
		cout<<rand()%1000*(int)pow(rand()%4+1,rand()%10)%(1000000)<<" ";
	}
	return 0;
}


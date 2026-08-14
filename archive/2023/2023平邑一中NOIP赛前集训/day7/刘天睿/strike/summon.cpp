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
	freopen("strike.in","w",stdout);
}
int main(){
	fil();
	srand(time(0));
	int n=rand()*rand()%10000+1;
	cout<<n<<endl;
	for(int i=1;i<=n;i++) {
		cout<<rand()%2+1<<" "; 
	}
	
	return 0;
}


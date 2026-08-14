#include <bits/stdc++.h>
using namespace std;
const int N=1e4+100;
int main(){
	freopen("a.in","w",stdout);
	int n=1e4,m=2e5;
	cout<<n<<" "<<m<<endl; 
	srand(time(0));
	int cnt=0;
	for(int i=1;i<=n-1;i++) {
		int u=i,v=i+1;
		int w=rand()%10+1;
		printf("%d %d %d\n",u,v,w);
		cnt++;
	} 
	for(int i=1;i<=n-1;i++) {
		int u=rand()%n+1,v=u;
		int w=rand()%10+1;
		printf("%d %d %d\n",u,v,w);
		cnt++;
	}
	for(int i=101;i<=1000;i++) {
		int u=rand()%n+1,v=rand()%n+1;
		for(int j=1;j<=10;j++) {
			int w=rand()%10+1;
			printf("%d %d %d\n",u,v,w);
			cnt++;
		}
	}
	while(cnt<=m){
		int u=rand()%n+1,v=rand()%n+1;
		int w=rand()%15+1;
		printf("%d %d %d\n",u,v,w);
		cnt++;
	}
	return 0;
}

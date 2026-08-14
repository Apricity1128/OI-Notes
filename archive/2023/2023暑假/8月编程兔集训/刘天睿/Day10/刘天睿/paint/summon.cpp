#include <bits/stdc++.h>
using namespace std;
int main(){
	freopen("thricomputer.in","w",stdout);
	srand(0);
	int n=3e5,m=1e6;
	cout<<n<<" "<<m<<endl; 
	int i=1;
	for(i=1;i<n;i++){
		int w=rand()%3;
		printf("%d %d %d\n",i,i+1,w);
	}
	for(;i<=m;i++){
		int u=rand()%n+1,v=rand()%n+1;
		int w=rand()%3;
		printf("%d %d %d\n",u,v,w);
	}
	
	return 0;
}

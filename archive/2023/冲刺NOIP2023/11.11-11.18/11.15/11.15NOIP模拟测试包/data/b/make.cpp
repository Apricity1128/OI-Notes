#include<cstdio>
#include<iostream>
#include<algorithm>
#include<ctime> 
#include<cstring>
int a[1010][1100];
using namespace std;
int x,y,m;
long long n;
int main(){
	freopen("b10.in","w",stdout);
	srand(time(NULL));
	x=2714;
	y=3916;
	n=1000000000000;
	m=1000000007;
	printf("%d %d %lld %d\n",x,y,n,m);
//	for(int i=1;i<=n;i++) printf("%d ",rand()%200);
	return 0;
}


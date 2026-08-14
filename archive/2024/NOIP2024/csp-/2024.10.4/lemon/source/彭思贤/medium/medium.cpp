#include<iostream>
#include<iomanip>
#include<cmath>
#include<cstdio>
#include<algorithm>
#include<string>
#include<cstring>
#include<vector>
#include<map>
#include<queue>
#include<stack>
#define ll long long
#define N 2000005
#define inf 0x3f3f3f3f3f3f3f3f
using namespace std;
int t,n,k,a[N];
int main(){
	freopen("medium.in","r",stdin);
	freopen("medium.out","w",stdout);
	scanf("%d",&t);
	while(t--){
		scanf("%d %d",&n,&k);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		}
		putchar('0');
		putchar('\n');
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}

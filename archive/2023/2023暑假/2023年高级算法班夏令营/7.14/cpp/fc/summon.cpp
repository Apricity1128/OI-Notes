#include <bits/stdc++.h>
#include <windows.h>
using namespace std;
#define ll long long
const int N=1e5;
int main(){
for(int t=1;t<=9;t++){
	char k[7]="fc1.in";
	k[2]=t+'0';
	freopen(k,"w",stdout);
	srand(time(0));
	int n=rand()%N+1,m=rand()%N+1;
	cout<<n<<" "<<m<<endl;
	for(int i=1;i<=n;i++){
		printf("%d ",rand()%10+1);
	}
	for(int i=1;i<=m;i++) {
		int opt=rand()%2+1,l=rand()%n+1,r=rand()%n+1;	
		if(r<l) swap(l,r);
		
		printf("%d %d %d",opt,l,r);
		if(opt==1) {
			int k=rand()%10+1;
			printf(" %d\n",k);
		}else{
			printf("\n");
		}
	}
	Sleep(1000);
}
 	return 0;
}

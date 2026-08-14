#include<bits/stdc++.h>
using namespace std;
__int128 pre[2000005];
int an[50],cnt=0;
int main(){
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
	int t;
	cin>>t;
	for(__int128 i=1;i<=(__int128)(2000000);i++){
		pre[i]=pre[i-1]+i*(i-1);
	}
	while(t--){
		cnt=0;
		__int128 n;
		long long x;
		string s;
		cin>>x>>s;
		n=x;
		__int128 ans=(n*n*n/2+n*n/2)-pre[n];
		while(ans!=0){
			an[++cnt]=ans%10;
			ans/=10;
		}
		an[1]++;
		for(int i=cnt;i>=1;i--){
			cout<<an[i];
		}
		cout<<"\n";
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}

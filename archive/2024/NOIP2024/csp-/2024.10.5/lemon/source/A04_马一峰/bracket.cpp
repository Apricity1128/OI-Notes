#include<bits/stdc++.h>
using namespace std;
int t,n;
string s;
int cnt;
long long ans;
int main(){
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
	scanf("%d",&t);
	while(t--){
		cin>>n;
		cin>>s;
		ans=0,cnt=0;
		s=" "+s;
		if(s[1]==s[2]){
			for(int i=1;i<=n;i++){
				ans=ans+(long long)(i*(n-i+1));
			}
		}
		else{
			for(int i=1;i<=n;i++){
				if(s[i]=='('){
					ans=ans+(n-i+2)/2;
				}
				else{
					ans=ans+n-i+1;
				}
			}
		}
		cout<<ans<<"\n";
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}

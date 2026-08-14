#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e7+5;
int t;
int n;
char c[N];
long long ans,f;
int main(){
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
	scanf("%d",&t);
	while(t--){
		ans=0,f=0;
		scanf("%d",&n);
		for(int i=1;i<=n;i++){
			scanf(" %c",&c[i]);
			if(c[i]==')')f=1;
		}
		if(f==0){
			long long i=1,j=n;
			while(i<j){
				ans+=2*i*j;
				i++;
				j--;
			}
			if(i==j)ans+=i*j;
			cout<<ans<<endl;
		}
		else{
			if(c[1]==')'&&n%2==0){
				long long x=n;
				while(x>0){
					ans+=x;
					ans+=x/2;
					x-=2;
				}
				cout<<ans<<endl;
			}
			else if(c[1]==')'&&n%2!=0){
				long long x=n;
				while(x>0){
					ans+=x;
					ans+=(x-1)/2;
					x-=2;
				}
				cout<<ans<<endl;
			}
			else if(c[1]=='('&&n%2==0){
				long long x=n;
				while(x>0){
					ans+=x/2;
					ans+=(x-1);
					x-=2;
				}
				cout<<ans<<endl;
			}
			else if(c[1]=='('&&n%2!=0){
				long long x=n;
				while(x>0){
					ans+=(x+1)/2;
					ans+=(x-1);
					x-=2;
				}
				cout<<ans<<endl;
			}
		}
	}
	return 0;
}


#include <bits/stdc++.h>
#define ull unsigned long long
using namespace std;
int T;
const int N=1000010;
char t[N],s[N];
unsigned long long mu[N],hash1[N],hash2[N];
ull Hash(int l,int r){
	return hash2[r]-(hash2[l-1])*mu[r-l+1];
}
int n,m;
int main(){
	cin>>T;
	mu[0]=1;
	for(int i=1;i<=200000 ;i++) mu[i]=mu[i-1]*31;
	while(T--) {
		scanf("%s",t);
		scanf("%s",s);
		hash1[0]=hash2[0]=0;		
		n=strlen(s),m=strlen(t);
		for(int i=1;i<=m;i++) hash1[i]=hash1[i-1]*31+(t[i-1]-'A'+1);
		for(int i=1;i<=n;i++) hash2[i]=hash2[i-1]*31+(s[i-1]-'A'+1);
		ull x=hash1[m];
		int ans=0;
		for(int i=1;i<=n-m+1;i++) {
			if(Hash(i,i+m-1)==x){
				ans++;
			} 
		}
		cout<<ans<<endl;
	}
	return 0;
}

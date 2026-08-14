#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+100,mod=1e9+7;
int read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
int dp[N],sum[N];
int border[N];
int l1,l2;
char s[N],p[N];
void get_border(){
	for(int i=1;i<l2;i++){
		int j=border[i];
		while(j&&p[i]!=p[j]) j=border[j];
		if(p[i]==p[j]) border[i+1]=j+1;
		else border[i+1]=0;
	}
}
void file(){
	freopen("col.in","r",stdin);
	freopen("col.out","w",stdout);
}
//ll ans=0;
void kmp(){
	get_border();
//	cout<<6<<endl;
	int j=0;
	sum[0]=1;
	for(int i=0;i<l1;i++) {
		if(i>0) sum[i]=sum[i-1]%mod;
		while(j&&s[i]!=p[j]) j=border[j];
		if(s[i]==p[j]) j++;
		if(j==l2) {
			//[i-l2+1,i] 匹配 
			if(i-l2<0) dp[i]=1;
			else 
				dp[i]=sum[i-l2]%mod; 	
			sum[i]=(sum[i]%mod+dp[i]%mod)%mod;
//			ans+=dp[i];	
//			cout<<i-l2+1<<" "<<dp[i]<<endl;
		}
	}
}
signed main(){
	file();
	scanf("%s",s);
	scanf("%s",p);
	l1=strlen(s),l2=strlen(p);
	kmp();
	cout<<sum[l1-1]%mod<<endl;
	return 0;
}


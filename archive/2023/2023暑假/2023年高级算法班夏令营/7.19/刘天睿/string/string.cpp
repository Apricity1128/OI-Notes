#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
const int N=1e4+100;
ll read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
//int n;
char s[N];
ull hash1[N],hash2[N];
ull ha1[N],ha2[N];
ull mu[N],mu2[N]; 
int n;
ull h1(int l,int r){
	return hash1[r]-hash1[l-1]*mu[(r-l+1)];
}
ull h2(int l,int r){
	return hash2[l]-hash2[r+1]*mu[(r-l+1)];
}
ull h3(int l,int r){
	return ha1[r]-ha1[l-1]*mu2[(r-l+1)];
}
ull h4(int l,int r){
	return ha2[l]-ha2[r+1]*mu2[(r-l+1)];
}
bool check(int l,int r){
	if(r==l) return 1;
	int mid=(l+r)/2;
	if((r-l+1)%2==0) {
		if((h1(l,mid)==h2(mid+1,r))&&(h3(l,mid)==h4(mid+1,r))) {
			return true;
		}else return false;
	}else{
		if((h1(l,mid)==h2(mid,r))&&(h3(l,mid)==h4(mid,r))) {
			return true;
		}else{
			return false;
		}
	}
}
const ull m=998244353;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%s",s+1);
	n=strlen(s+1);
	mu[0]=mu2[0]=1;
	for(int i=1;i<=n;i++) mu[i]=mu[i-1]*(ull)131,mu2[i]=mu2[i-1]*m;
	for(int i=1;i<=n;i++) {
		hash1[i]=hash1[i-1]*(ull)131+(ull)(s[i]-'a'+1);
		ha1[i]=ha1[i-1]*m+(ull)(s[i]-'a'+1);
	}
	for(int i=n;i>=1;i--) hash2[i]=hash2[i+1]*(ull)131+(ull)(s[i]-'a'+1),ha2[i]=ha2[i+1]*m+(ull)(s[i]-'a'+1);
	int ans=0;
	for(int i=1;i<n;i++) { //A:[i-len+1,i] ,B:[i+1,i+len] 
		int res2=0,res1=0; //l-len
		//binory-search is wrong!
		for(int j=1;j<=i;j++) {
			if(check(j,i)) {
				res1=i-j+1;
				break;
			}
		}
		for(int j=n;j>=i+1;j--) {
			if(check(i+1,j)) {
				res2=j-i;
				break;
			}
		}
		ans=max(ans,res2+res1);
	}
	cout<<ans<<endl;
	return 0;
}


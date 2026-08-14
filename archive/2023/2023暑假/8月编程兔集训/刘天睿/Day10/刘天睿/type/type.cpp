#include <bits/stdc++.h>
using namespace std;
const int N=1e5+100;
char s[N],t[N];
void fil(){
	freopen("type.in","r",stdin);
	freopen("type.out","w",stdout);
} 
#define ull unsigned long long
ull h1[N],h2[N];ull mu[N];

ull ha1(int l,int r){
	return h1[r]-h1[l-1]*mu[r-l+1];//(r-l);
}
ull ha2(int l,int r){
	return h2[r]-h2[l-1]*mu[r-l+1];
}
int main(){
	fil();
	scanf("%s",s+1);
	scanf("%s",t+1);
	int n=strlen(s+1),m=strlen(t+1);
	mu[0]=1;
	for(int i=1;i<=n;i++) mu[i]=mu[i-1]*131;
	for(int i=1;i<=n;i++) {
		h1[i]=h1[i-1]*131+s[i]-'a'+1;
	}
	for(int i=1;i<=m;i++){
		h2[i]=h2[i-1]*131+t[i]-'a'+1;
	}
	int j=1;
	int ans=0;
	for(int i=1;i<=n;){
		if(ha1(i,i+m-1)==ha2(1,m)) {
			ans++;
			i=i+m;
			continue;
		}else{
			i++;
			ans++;
		}
	}
	cout<<ans;
	return 0;
}

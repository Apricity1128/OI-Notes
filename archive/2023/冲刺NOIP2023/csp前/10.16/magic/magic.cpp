#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("magic.in","r",stdin);
	freopen("magic.out","w",stdout);
}
const int N=2e5+100;
char s[N];
#define ull unsigned long long
ull hash[N];
const int mod=1e9+7;
/*
*/
int f[100],g[100];
int calc(char x){
	if(x>='a'&&x<='z') return x-'a'+1;
	else return 27+x-'A';
}
int a[N];
int cnt[100];
char b[N];
map<vector<int>,int> mp;
signed main(){
//	fil();
	int n=read();
	scanf("%s",s);
	for(int i=0;i<n;i++) {
		b[i]=s[i];
	} 
	sort(b,b+n);
	int tot=unique(b,b+n)-b-1;
	for(int i=0;i<n;i++) {
		a[i]=lower_bound(b,b+tot,s[i])-b;
	}
	int ans=0;
	vector<int>cnt(tot,0);
	mp[cnt]=1;
	for(int i=0;i<n;i++) {
		if(s[i]==b[0]) {
			for(int j=0;j<cnt.size();j++) {cnt[j]++;
			}
		}else{
			cnt[a[i]-1]--;
		}
//		cout<<i<<" ";
//		for(int j=0;j<cnt.size();j++) cout<<cnt[j]<<" ";
//		cout<<endl;
		ans+=mp[cnt];	
		ans%=mod;
//		cout<<mp[cnt]<<endl;
		mp[cnt]++;
	}
	cout<<ans<<endl;
	return 0;
}

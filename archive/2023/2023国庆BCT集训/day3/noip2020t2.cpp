#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int T,n,Z[2001000],sum[30],CN,BN;
ll res;
char s[2001000];
#define lowbit(x) (x&-x)
int t[30];
void modify(int x,int k){
	while(x<=30) {
		t[x]+=k;
		x+=lowbit(x);
	}
	return ;
}
int query(int x){
	int ans=0;
	while(x) {
		ans+=t[x];
		x-=lowbit(x);
	}	
	return ans;
}
int tong[30],ans[2001000],ans2[2001000];
int main(){
	scanf("%d",&T);
	while(T--){
		scanf("%s",s),n=strlen(s),memset(sum,0,sizeof(sum)),memset(ans,0,sizeof ans),memset(tong,0,sizeof tong),memset(t,0,sizeof t),res=CN=BN=0;
		int Centre=-1,Rpos=-1;
		for(int i=1;i<n;i++){
			if(i<=Rpos)Z[i]=min(Z[i-Centre],Rpos-i+1);
			else Z[i]=0;
			while(i+Z[i]<n&&s[Z[i]]==s[i+Z[i]])Z[i]++;
			if(i+Z[i]>Rpos)Centre=i,Rpos=i+Z[i]-1;
		}
		for(int i=n-1;i>=1;i--) {
			ans[i]=ans[i+1];
			if(tong[s[i]-'a']) ans[i]--;
			else ans[i]++;
			tong[s[i]-'a']^=1;
		}
		memset(tong,0,sizeof tong);
		memset(ans2,0,sizeof ans2);
		for(int i=0;i<n;i++) {
			if(i!=0) ans2[i]=ans2[i-1];
			if(tong[s[i]-'a']) ans2[i]--;
			else ans2[i]++;
			tong[s[i]-'a']^=1;
		}
		CN=ans2[n-1];
		for(int i=1;i<n;i++){
			int C1=ans[i];
			int tot=min(Z[i],n-i-1)/i+1;
			int N1=(tot+1)>>1,N2=(tot)>>1;
			res+=(query(ans[i]+1)*N1);
			res+=(query(ans2[n-1]+1)*N2);
			modify(ans2[i-1]+1,1);
		}
		printf("%lld\n",res);
	}
	return 0;
}

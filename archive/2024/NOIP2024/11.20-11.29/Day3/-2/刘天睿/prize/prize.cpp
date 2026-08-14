#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("prize.in","r",stdin);
	freopen("prize.out","w",stdout);
}
const int mod=1e9+7;
const int N=5e6+500;
char s[N];int f[N];
int cnt0[N],cnt1[N],g[N];
int p1[N],p2[N];vector<int>del[N];
int inq[N];
signed main(){
	fil();
	scanf("%s",s+1);
	int ans=0,tot=0;
	int n=strlen(s+1);
	for(int i=1;i<=n+1;i++) {
		cnt0[i]=cnt0[i-1];cnt1[i]=cnt1[i-1];
		if(s[i]=='1') ans++,cnt1[i]++;
		else if(s[i]=='0') ans--,cnt0[i]++;
		else tot++;
	}
	int pos1=0;
	for(int i=1;i<=n+1;i++) {
		p1[i]=pos1;
		if(s[i]=='0') pos1=i; 
	}
	int pos2=n+2;
	for(int i=n+1;i>=1;i--) {
		if(s[i]=='1') pos2=i;
		p2[i]=pos2;		
} 
	p2[n+3]=p2[n+1];
	int sum=1;g[n+1]=f[n+1]=1;
	inq[n+1]=1;
	if(n<=5000) {
		for(int i=n-1;i>=1;i-=2) {	
			for(int j=i+1;j<=n;j+=2) {
				int mid=(i+j)/2;
				if((cnt1[mid]-cnt1[i-1])==0&&(cnt0[j]-cnt0[mid]==0)) {
					(g[i]+=g[j+1])%=mod;
				}
			}
		}	
		cout<<g[1]<<"\n";
		return 0;
	}
	for(int i=n-1;i>=1;i-=2) {	
		if(2*p1[i]-i>=0) {
			del[2*p1[i]-i].push_back(i);
		}
		for(int x:del[i]) {
			if(inq[x]) {
				inq[x]=0,sum=(sum-f[x]+mod)%mod;
			}
		} 
		int t=p2[i]; 
		if(p2[i]!=p2[i+2]) {
			for(int j=p2[i];j<p2[i+2];j++) if(inq[j]) {
				sum=(sum-f[j]+mod)%mod,inq[j]=0;
			}
		}
		inq[i]=1;
		f[i]=sum;
		sum=(sum+f[i])%mod;
		if(i==n+1) continue;
	}
	cout<<f[1]<<"\n";
	return 0;
}
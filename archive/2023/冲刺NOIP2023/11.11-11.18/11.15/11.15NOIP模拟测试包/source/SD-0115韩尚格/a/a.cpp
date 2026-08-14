#include<iostream>
#define int long long
using namespace std;
int n,s,m;
const int N=1e2+5,mod[2]={998244353,1000000007},B=19491001;
int a[N],pw[N][2];
int k,tag;
signed main(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
	cin>>n>>s>>m>>k;
	pw[0][0]=pw[0][1]=1;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		pw[i][0]=pw[i-1][0]*B%mod[0];
		pw[i][1]=pw[i-1][1]*B%mod[1];
	}
	int v0=0,v1=0;
	for(int j=1;j<=n;j++){
		v0=(v0+pw[j-1][0]*a[j])%mod[0];
		v1=(v1+pw[j-1][1]*a[j])%mod[1];
	}
	for(int i=1;i<=k;i++){
		swap(a[s],a[m]);
		int t=a[1];
		for(int j=1;j<n;j++) a[j]=a[j+1];
		a[n]=t;
		int val0=0,val1=0;
		for(int j=1;j<=n;j++){
			val0=(val0+pw[j-1][0]*a[j])%mod[0];
			val1=(val1+pw[j-1][1]*a[j])%mod[1];
		}
		if(val0==v0&&val1==v1){
			k%=i;
			tag=1;
			break;
		}
	}
	if(!tag){
		for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	}
	else{
		for(int i=1;i<=k;i++){
			swap(a[s],a[m]);
			int t=a[1];
			for(int j=1;j<n;j++) a[j]=a[j+1];
			a[n]=t;
		}
		for(int i=1;i<=n;i++) cout<<a[i]<<" ";
	}
	return 0;
}

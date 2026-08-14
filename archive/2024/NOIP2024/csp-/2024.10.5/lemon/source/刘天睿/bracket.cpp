#include <bits/stdc++.h>
#define ll long long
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
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
}
int n;
const int N=2e6+500;
int a[N];
namespace sub1{
	void work() {
		int ans=0;
		for(int i=1;i<=n;i++) {
			int mn=1e9,sum=0;
			for(int j=i;j<=n;j++) {
				sum+=a[j];
				mn=min(mn,sum);
//				cout<<i<<" "<<j<<" "<<sum<<" "<<mn<<" "<<abs(sum)+(mn<0&&mn!=sum)<<endl;
				ans+=(abs(sum)+(mn<0&&mn!=sum));
			}
		}
		cout<<ans<<"\n";
	}
}

char s[N];
int T[N*2],q[N],h[N],pos[N*2],sum[N];
void work() {
	n=read();
	scanf("%s",s+1);
	for(int i=1;i<=n;i++) a[i]=0;
	for(int i=1;i<=n;i++) {
		if(s[i]=='(') a[i]=1;
		else a[i]=-1;
		T[i]=T[i+n]=pos[i]=pos[i+n]=0;
		h[i]=0,sum[i]=sum[i]=0;
	}
	sub1::work();return ;
	
	int delta=n;
	int head=0,tail=1;
	for(int i=1;i<=n;i++) s[i]=s[i-1]+a[i],q[i]=0;
	int cnt=0; 
	stack<int>st;
	int len=0,res=0;
	for(int l=n;l>=1;l--) {
		T[s[l]+n]++;
		pos[s[l]+n]=l;
		len++;
		if(a[l]==1) { //(
			sum[l]=(sum[l+1]+len);
			sum[l]-=(n-l+1)-len;
		}else{ //)
			len+=(T[s[l]+n]);
			sum[l]=(sum[l+1]-len);
			sum[l]+=(n-l+1)-len;
		}
		res+=sum[l];
//		cout<<sum[l]<<" ";
		int r=pos[s[l-1+n]-1];
		if(r==0) continue;
		res+=((n-r+1)-h[r-1]);
	}
	cout<<res<<endl;
}
int main(){
	fil();
	int T=read();
	while(T--) {
		work();
	}
	return 0;
}



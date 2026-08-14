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
	freopen("quadruple.in","r",stdin);
	freopen("quadruple.out","w",stdout);
}
const int mod=1e9+9;
const int N=5e6+500;
int h[N],cnt[N];char s[N];
int n,mi[N];
int hsh(int l,int r) {
	return (h[r]-h[l-1]*mi[r-l+1]%mod+mod)%mod;
}
namespace sub1 {
	void work() {
		mi[0]=1;
		n=strlen(s+1);
		for(int i=1;i<=n;i++) mi[i]=mi[i-1]*131%mod;
		for(int i=1;i<=n;i++) h[i]=(h[i-1]*131%mod+(s[i]-'a'+1))%mod;
		for(int i=1;i<=n/4;i++) {
			if(hsh(1,i)==hsh(i+1,2*i) )  {
				for(int j=0;2*i+j+2*i<=n;j++) {
					if(hsh(2*i+j+1,2*i+j+2*i)==hsh(1,2*i)) {
						cnt[2*i+j+2*i]++;
					}
				}
			}
		}
		int m=1e5,k=(n+m-1)/m;
		for(int i=1;i<=n;i+=k) {
			int sum=0;
			for(int j=i;j<=i+k-1&&j<=n;j++) sum+=cnt[j];
			cout<<sum<<"\n";
		}
	}
}
//namespace sub2 {
//char s[N],p[N];
//int border[N];
//int l1,l2;
//void get_border(){
//	for(int i=1;i<l2;i++){
//		int j=border[i];
//		while(j&&p[i]!=p[j]) j=border[j];
//		if(p[i]==p[j]) border[i+1]=j+1;
//		else border[i+1]=0;
//	}
//	for(int i=1;i<l2;i++) {
//		int j=border2[i];
//		while(j&&p[i]!=p[j]) j=border[j];
//		if(p[i]==p[j]) border2[i+1]=j+1;
//		else border2[i+1]=0;
//	}
//}
//void kmp(){
//	get_border();
//	int j=0;
//	for(int i=0;i<l1;i++) {
//		while(j&&s[i]!=p[j]) j=border[j];
//		if(s[i]==p[j]) j++;
//		if(j==l2) {
//			cout<<i-l2+2<<endl;
//		}
//	}
//}
//int main(){
//	cin>>s>>p;
//	l1=strlen(s),l2=strlen(p);
//	kmp();
//	for(int i=1;i<=l2;i++) {
//		cout<<border[i]<<" ";
//	}
//	return 0;
//}
//}
signed main(){
	fil();
	scanf("%s",s+1);
	sub1::work();
	return 0;
}
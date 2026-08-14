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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int n,m;
const int mod=998244353;const int N=555;
struct Mat{
	int a[6][6];
	Mat() {
		memset(a,0,sizeof a);
	}
	void init() {
		for(int i=0;i<m;i++) a[i][i]=1;
	}
	int * operator [] (int x) {
		return a[x];
	}
	Mat operator * (Mat b) const{
		Mat c;
		for(int k=0;k<m;k++) {
			for(int i=0;i<m;i++) {
				for(int j=0;j<m;j++) {
					c.a[i][j]=(c.a[i][j]+a[i][k]*b.a[k][j]%mod)%mod;
				}
			}
		}
		return c;
	}
	Mat operator + (Mat b) const{
		Mat c;
		for(int i=0;i<m;i++) {
			for(int j=0;j<m;j++) c.a[i][j]=(a[i][j]+b.a[i][j])%mod;
		}
		return c;
	}
}trans,mi[201],mi2[N],mi3[N][11];
Mat h[N];
char s[N];
Mat ksm(Mat a,int b) {
	if(b==1) return a;
	Mat s=ksm(a,b/2);s=s*s;
	if(b%2==1) s=s*a;
	return s;
}
signed main(){
//	fil();
	scanf("%s",s+1);
	n=strlen(s+1);
	m=read();
	for(int i=0;i<m-1;i++) {
		trans[i+1][i]=1;
	}
	for(int i=0;i<m;i++) trans[i][m-1]=1;
	mi[0].init();mi2[0].init();
	for(int i=1;i<=200;i++) mi[i]=mi[i-1]*trans;
	mi2[0]=trans;
	for(int i=1;i<=500;i++) mi2[i]=ksm(mi2[i-1],10);
	for(int i=1;i<=500;i++) {
		mi3[i][0].init();
		for(int j=1;j<10;j++) 
			mi3[i][j]=mi3[i][j-1]*mi2[i];
	}
	h[0].init();
	for(int i=1;i<=n;i++) {
		Mat f;	
		f=mi[s[i]-'0'];int x=s[i]-'0';
		for(int j=i-1;j>=0;j--) {
			h[i]=(h[i]+h[j]*f);
			if(j>0)f=f*mi3[i-j][s[j]-'0'];
		}
	}
	cout<<h[n][m-1][m-1]<<endl;
	return 0;
}


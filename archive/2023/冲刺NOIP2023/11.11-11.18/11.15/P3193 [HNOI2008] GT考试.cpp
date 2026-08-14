#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("wander.in","r",stdin);
//	freopen("a.out","w",stdout);
}
const int M=22;
int n,m,mod;
struct ma{
	int a[M][M];
	ma() {
		memset(a,0,sizeof a); 
	}
	int * operator [] (int x) {
		return a[x];
	}
	ma operator * (const ma b) const{
		ma c;
		for(int i=0;i<m;i++) {
			for(int j=0;j<m;j++) {
				for(int k=0;k<m;k++) {
					c[i][j]=(c[i][j]+a[i][k]*b.a[k][j]%mod)%mod;  //mod phi
				}
			}
		}
		return c;
	}
}a,b,c;
ma ksm(ma a,int b){
	if(b==1) return a;
	ma s=ksm(a,b/2);
	s=s*s;
	if(b&1) s=s*a;
	return s;
}
char s[M];
int border[M];
int main() {
//	fil();
	n=read(),m=read(),mod=read();
	for(int i=1;i<=m;i++) scanf(" %c",&s[i]);
	int j=0;
	for(int i=2;i<=m;i++) {
		while(j&&s[j+1]!=s[i]) {
			j=border[j];
		}
		if(s[j+1]==s[i]) j++;
		border[i]=j;
	}	
	//g[i][j]:多少种数字可以使得原本匹配i，加入后匹配j 
	for(int i=0;i<m;i++) {
		for(char h='0';h<='9';h++) {
			int j=i;
			while(j&&s[j+1]!=h) {
				j=border[j];
			}
			if(s[j+1]==h) j++;
			b[i][j]++;
		}
	}
	b=ksm(b,n);
	a[0][0]=1;
	c=a*b;
	int ans=0;
	for(int i=0;i<m;i++) {
		ans=(ans+c[0][i])%mod;
	}
	cout<<ans<<endl;
	return 0;
}

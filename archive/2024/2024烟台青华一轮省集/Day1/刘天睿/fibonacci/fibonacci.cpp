#include <bits/stdc++.h>
#include <time.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("ex_fibonacci3.in","r",stdin);
	freopen("fibonacci.out","w",stdout);
}
const int N=5e5+5;
char c[N]; 
string a[35];
int n,m;
int v[N*2],tot;
int work(int st,int j) {
	int id=1,cnt=0,i=st;
	for(i=st;i<=m;i++) {
		while(a[j][cnt]!=c[i]) {
			cnt++;
			if(cnt>=a[j].size()) return i;
		}
	} 
	return i;
}
int main() {
//	fil();
	a[1]="b";a[2]="a";
	scanf("%s",c+1);
	m=strlen(c+1); 
	n=31;
	for(int i=3;i<=n;i++) {
		a[i]=a[i-1]+a[i-2];
	}
	for(int i=1;i<=m;i++) {
		if(c[i]=='a') {
			f[i][1]=i+1;
			f[i][2]=i;
		}else{
			f[i][2]=i+1;
			f[i][1]=i;
		}
	}
	for(int i=1;i<=m;i++) {
		for(int j=3;j<=n;j++) f[i][j]=f[f[i][j-1]][j-2];
	} 
	for(int i=1;i<=3*m;i++) {
		for(int j=1;j<=31;j++) {
					
		}
	}
	int cnt=0;
	int ans=1e9,pos=0,i=0;
	while(((double)clock()/CLOCKS_PER_SEC )<(1.9)) {
		int t=work(i);
		if(ans>t) {
			ans=t;
		}
		i++;
		if(i+m+1>=b.size()) break;
	}
	cout<<ans<<endl;
	return 0;
}

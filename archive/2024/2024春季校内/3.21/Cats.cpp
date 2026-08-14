#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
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
const int N=1e5+500;
int f[105][N],d[N],a[N],s[N];
int q[N]; 
int T;
int Y(int i) {
	return f[T-1][i]+s[i];//+a[i]*i;
}
double slope(int x1,int x2) {
	int y1=Y(x1),y2=Y(x2);
	return ((y2-y1)*1.0)/((x2-x1)*1.0);
}
signed main(){
	int n=read(),m=read(),p=read();
	for(int i=2;i<=n;i++) d[i]=read()+d[i-1];
	for(int i=1;i<=m;i++) {
		int h=read(),t=read();
		a[i]=t-d[h];
	}
	sort(a+1,a+1+m);
	memset(f,0x3f,sizeof f);
	f[0][0]=0;
	for(int i=1;i<=m;i++) s[i]=s[i-1]+a[i];
	for(int i=1;i<=p;i++) {
		T=i;
		int h=1,t=1;
		q[h]=0;
		for(int j=1;j<=m;j++) {
			while(h<t&&slope(q[h],q[h+1])<=a[j]) h++;
			f[i][j]=Y(q[h])-a[j]*q[h]-s[j]+a[j]*j;
			while(h<t&&slope(q[t-1],q[t])>=slope(q[t],j)) t--;
			q[++t]=j;
		}
		
	}
	cout<<f[p][m]<<endl;
	return 0; 
}

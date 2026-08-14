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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1.5e6+5;
double p[N],s[N];
double sgn(int x) {
	if(x%2==1) return -1;
	else return 1;
}
const double eps=1e-10;
int main(){
//	fil();
	int n=read(),res=0;
	for(int i=0;i<(1<<n);i++) {
		cin>>s[i];
		if(s[i]>0) res|=i;
	}
	if(res!=((1<<n)-1)) return puts("INF"),0;
	for(int i=0;i<n;i++) {
		for(int j=0;j<(1<<n);j++) {
			if(j&(1<<i)) s[j]+=s[j^(1<<i)];
		}
	}
	
	for(int i=0;i<(1<<n);i++) s[i]=(s[i]);
	for(int i=1;i<(1<<n);i++) p[i]=(1.00)/(1.00-s[(1<<n)-1-i])*sgn(__builtin_popcount(i)+1);
	double ans=0;
	for(int i=0;i<(1<<n);i++) {
		ans+=p[i];
//		cout<<p[i]<<endl;
	} 
	printf("%.10lf",ans);
	
	return 0;
}


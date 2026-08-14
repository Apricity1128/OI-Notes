#include <bits/stdc++.h>
#define int __int128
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
	freopen("power.in","r",stdin);
	freopen("power.out","w",stdout);
}
const int N=5e6+500;
vector<int>a[N];
pii val[N];
int ksm(int a,int b){
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s;
	if(b%2==1) s=s*a;
	return s;
}
int calc(int id,int pos) {
	if(pos==a[id].size()-1) {
		return a[id][pos];
	}
	return ksm(a[id][pos],calc(id,pos+1));
}
void print(int x) {
	if(x<0) putchar('-'),x=-x;
	if(x<=9) {
		putchar(x%10+'0');
		return ;
	}
	print(x/10);putchar(x%10+'0');
}
signed main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		int k=read();
		for(int j=1;j<=k;j++) {
			int x=read();a[i].push_back(x);
		}
	}
	for(int i=1;i<=n;i++) {
		val[i].fi=calc(i,0);val[i].se=i;
	}
	sort(val+1,val+1+n);
	//int m=unique(val+1,val+1+n)-val-1;
	for(int i=1;i<=n;i++) {
		print(val[i].se);putchar('\n');
	}
	
	return 0;
}
/*
111094604394238411948127449380774644027
*/

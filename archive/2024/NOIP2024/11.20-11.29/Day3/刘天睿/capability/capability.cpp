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
	freopen("capability.in","r",stdin);
	freopen("capability.out","w",stdout);
}
const int N=1e3+50;
int e[N][N],tot;
int calc(int x) {
	return x*(x-1)*(x-2)/6;
}
void work(int t) {
	if(t==1) {
		for(int i=1;i<=3;i++) {
			for(int j=1;j<=3;j++) {
				if(i!=j) {
					e[i+tot][j+tot]=1;
				}
			}
		}tot+=3;
		return ;
	}else if(t==2) {
		for(int i=1;i<=3;i++) {
			for(int j=1;j<=3;j++) {
				if(i!=j) {
					e[i+tot][j+tot]=1;
				}
			}
		}
		e[tot+4][tot+1]=e[tot+1][tot+4]=1;
		e[tot+4][tot+2]=e[tot+2][tot+4]=1;
		tot+=4;return ;
	}
	int l=3,r=500,res=-1;
	while(l<=r) {
		int mid=(l+r)/2;
		if(calc(mid)<t) {
			l=mid+1;res=mid;
		}else{
			r=mid-1;
		}
	}
	for(int i=1;i<=res;i++) {
		for(int j=1;j<=res;j++) {
			if(i!=j) {
				e[i+tot][j+tot]=1;
			}
		}
	}	
	tot+=res;
	work(t-calc(res));
}
signed main(){
	fil();
	int n=read();
	work(n);
	cout<<tot<<"\n";
	for(int i=1;i<=tot;i++) {
		for(int j=i+1;j<=tot;j++) {
			cout<<e[i][j]<<" ";
		}
		cout<<"\n";
	}
	return 0;
}


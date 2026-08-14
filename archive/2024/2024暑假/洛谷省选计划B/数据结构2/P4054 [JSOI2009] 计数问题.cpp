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
#define lowbit(x) (x&-x)
const int N=315;
int n,m;
int a[N][N];
struct bit{
	int t[N][N];
	void upd(int x,int y,int k) {
		for(int i=x;i<=n;i+=lowbit(i)) {
			for(int j=y;j<=m;j+=lowbit(j)) {
				t[i][j]+=k;
			}
		}
	}
	int qry(int x,int y) {
		int ans=0;
		for(int i=x;i;i-=lowbit(i)) {
			for(int j=y;j;j-=lowbit(j)) {
				ans+=t[i][j];
			}
		}
		return ans;
	}
}t[105]; 
int main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			a[i][j]=read();
			t[a[i][j]].upd(i,j,1);
		}
	}
	int Q=read();
	for(int i=1;i<=Q;i++) {
		int op=read();
		if(op==1) {
			int x=read(),y=read(),c=read();
			t[a[x][y]].upd(x,y,-1);
			a[x][y]=c;
			t[a[x][y]].upd(x,y,1);
		}else{
			int x1=read(),x2=read(),y1=read(),y2=read(),c=read();
//			cout<<c<<" "<<t[c].qry(x2,y2)<<endl;
			printf("%d\n",t[c].qry(x2,y2)+t[c].qry(x1-1,y1-1)-t[c].qry(x1-1,y2)-t[c].qry(x2,y1-1));
		}
	}
	return 0;
}


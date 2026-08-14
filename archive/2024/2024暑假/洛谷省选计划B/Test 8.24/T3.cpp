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
	freopen("capella2.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=505;
int col[N][N];
int n,m;
void work() {
	 n=read(),m=read();
	for(int i=1;i<=m+1;i++) {
		for(int j=1;j<=m+1;j++) col[i][j]=0;
	}
	if(n==1) {
		puts("Yes");
		for(int i=1;i<=m;i++) {
			for(int j=1;j<=m-i+1;j++) {
				cout<<j<<" ";
			}
			cout<<"\n";
		}
		return ;		
	}
	if(m==n) {
		for(int i=1;i<n;i++) {
			for(int j=1;j<=n-i;j++) {
				col[i][i+j]=read();
				col[i+j][i]=col[i][i+j];
			}
		}
		for(int i=1;i<=n;i++) {
			set<int>st;
			for(int j=1;j<=n;j++) {
				if(j==i) continue;
				st.insert(col[i][j]);
			}
			for(int j=1;j<=m;j++) {
				if(st.find(j)==st.end()) {
					col[i][m+1]=col[m+1][i]=j;
				}
			}
		}
		for(int i=1;i<=m+1;i++) {
			set<int>st;
			for(int j=1;j<=m+1;j++) {
				if(i==j) continue;
				if(col[i][j]<=0) {
					puts("No");return ;
				}
				if(i!=j) st.insert(col[i][j]);
			}
			if(st.size()!=m) {
				puts("No");return ;
			}
		}
		puts("Yes");
		for(int i=1;i<=m;i++) {
			for(int j=1;j<=m-i+1;j++) {
				cout<<col[i][i+j]<<" ";
			}
			cout<<"\n";
		}
		return ;
	}
}
int main(){
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}


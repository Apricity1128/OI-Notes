#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("nana.in","r",stdin);
	freopen("nana.out","w",stdout);
}
const int N=4000;
#define ull unsigned long long
string f[N][N];
//ull minn(ull a,ull b) {
//	int l=1,r=n,mid,res;
//	while(l<=r) {
//		mid=l+r>>1;
//		if()
//	}
//} 
int main() {
//	fil();
	string s;cin>>s;
	int n=s.size();
	int m=log2(n);
	for(int i=n-1;i>=0;i--) {
		for(int j=0;j<(1<<m);j++) {
			string x="";x+=s[i];
			f[i][j]=x+f[i+1][j];
			for(int k=0;k<m;k++) {
				if((1<<k)&j) {
				} else{
					
					f[i][j]=min(f[i][j],f[i+(1<<k)][j|(1<<k)]);
				}
			}
		}
	}
	cout<<f[0][0]<<endl;
	return 0;
}


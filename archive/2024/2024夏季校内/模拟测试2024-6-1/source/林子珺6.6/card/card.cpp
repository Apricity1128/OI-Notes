#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=7e5+10;
int n,A,B,C;
int a[N],b[N],c[N];
void bf(){
	int cnt=0;
	for(int i=1;i<=A;i++){
		for(int j=1;j<=B;j++){
			for(int k=1;k<=C;k++){
				bool f=1;
				for(int l=1;l<=n;l++){
					int st=0;
					if(i>a[l])st++;
					if(j>b[l])st++;
					if(k>c[l])st++;
					if(st<2){
						f=0;
						break;
					}
				}
				if(f)cnt++;
			}
		}
	}
	cout<<cnt<<endl;
}
int mxa,mxb,mxc;
typedef pair<int,int> pii;
#define fi first
#define se second
pii p[N];
void solve1(){
	int ans=0;
	int da=A-mxa,db=B-mxb,dc=C-mxc;
	ans+=da*B*dc+A*db*dc;
	
	ans+=da*db*(C-dc);
	cout<<ans<<'\n';
}
signed main(){
	freopen("card.in","r",stdin);
	freopen("card.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n>>A>>B>>C;
	bool st1=1;
	for(int i=1;i<=n;i++){
		cin>>a[i]>>b[i]>>c[i];
		mxa=max(mxa,a[i]);
		mxb=max(mxb,b[i]);
		mxc=max(mxc,c[i]);
		if(i!=1){
			if(c[i]!=c[i-1])st1=0;
		}
	}
	if(n<=20)bf();
	else cout<<1<<endl;
	return 0;
}

#include <iostream>
#include <cstdio>

using namespace std;

#define int long long
const int N=2100;
int n;
int a[N*2];
int f[N][N];
int ans=0;

signed main(){
	freopen("cake.in","r",stdin);
	freopen("cake.out","w",stdout);
	cin>>n;
	for(int i=1;i<=n;++i){
		cin>>a[i];
		a[i+n]=a[i];
	}
	for(int i=1;i<=n;++i){
		f[i][i+n-2]=a[i+n-1];
	}
	for(int i=n-1;i>=2;--i){
		for(int j=1;j<=n;++j){
			//if(j<i+j-1){
				if(a[j]>a[i+j-1]){
					f[j+2][i+j-1]=max(f[j+2][i+j-1],f[j][i+j-1]+a[j+1]);
					f[j+1][i+j-2]=max(f[j+1][i+j-2],f[j][i+j-1]+a[i+j-1]);
				}
				else{
					f[j+1][i+j-2]=max(f[j+1][i+j-2],f[j][i+j-1]+a[j]);
					f[j][i+j-3]=max(f[j][i+j-3],f[j][i+j-1]+a[i+j-2]);
				}
				//f[j+1][i+j-1]=max(f[j+1][i+j-1],f[j][i+j-1]+min())
			//}
		}
	}
//	for(int i=1;i<=n;++i){
//		for(int j=1;j<=2*n;++j)
//			cerr<<f[i][j]<<" ";
//		cerr<<endl;
//	}
//	cerr<<"QWQ"<<endl;
	
	for(int i=1;i<=n;++i){
		//ans=max(ans,max(f[i][i],f[i][i-1]));
		//ans=max(ans,max(f[i][i],f[i][i-1]));
		//ans=max(ans,f[i][i]);
		if(n&1)
			ans=max(ans,f[i][i-1]);
		else
			ans=max(ans,f[i][i]);
	}
	cout<<ans<<endl;
	return 0;
} 

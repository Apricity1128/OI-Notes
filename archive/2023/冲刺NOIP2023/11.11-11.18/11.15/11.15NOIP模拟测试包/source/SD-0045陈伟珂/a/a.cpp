/*#include <iostream>
#include <map>
#include <cstdio>

using namespace std;

#define int long long 

const int N=88;
int n,s,m,k;
int a[N];

void go_left(){
	for(int i=1;i<=n;++i){
		a[i-1]=a[i];
	}
	a[n]=a[0];
}

signed main(){
//	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
	cin>>n>>s>>m>>k;
	for(int i=1;i<=n;++i){
		cin>>a[i];
	}
	cerr<<"QWQ"<<k<<" "<<n<<endl;
	int tt=0,ttt=k%n;
		for(int i=1;i<=30;++i){
			//for(int j=1;j<=n;++j){
			//	for(int k=1;k<=n;++k){
					++tt;
					swap(a[s],a[m]);
					go_left();
					cerr<<i<<":";
					for(int j=1;j<=n;++j)
						cerr<<a[j]<<" ";
					cerr<<endl;
		//			if(tt==ttt)
		//				break;
		//		}
		//		if(tt==ttt)
		//			break;
		//	}
			//if(tt==ttt)
			//	break;
		}
	for(int i=1;i<=n;++i)
		cout<<a[i]<<" ";
	cout<<endl;
	return 0;
}
*/
#include <iostream>
#include <cstdio>

using namespace std;

#define int long long 

const int N=88;
int n,s,m,k;
int a[N];
int ans[N];

signed main(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
	cin>>n>>s>>m>>k;
	for(int i=1;i<=n;++i)
		cin>>a[i];
	int qt=0;
	for(int i=1;i<s;++i){
		++qt;
		ans[i]=a[(m+n+(qt+k-s+(n-(m-s)))%(n-(m-s))-1)%n+1];
	}
	for(int i=m;i<=n;++i){
		++qt;
		ans[i]=a[(m+n+(qt+k-s+(n-(m-s)))%(n-(m-s))-1)%n+1];
	}
	for(int i=s;i<m;++i){
		ans[i]=a[((i-s)+k-1)%(m-s)+s];
	}
	for(int i=1;i<=n;++i)
		cout<<ans[i]<<" ";
	cout<<endl;
	return 0;
}

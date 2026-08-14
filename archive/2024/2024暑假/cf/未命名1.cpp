// LUOGU_RID: 169557261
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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int n,m,q;
vector<int>vec;
const int N=5e5+500;
int a[N],b[N],sum1[N],sum2[N];
int qry() {
	int x=lower_bound(vec.begin(),vec.end(),-sum1[n])-vec.begin();
	auto p=lower_bound(vec.begin(),vec.end(),-sum1[n]);--p;
	if(p==vec.begin()-1) p=vec.end()-1;
//	for(int x:vec) cout<<x<<" ";
//	cout<<endl;
//	cout<<sum1[n]<<" "<<vec[x]<<" "<<(*p)<<endl;
	return min(abs(*p+sum1[n]),abs(vec[x]+sum1[n]));
}
signed main(){
	//fil();
	n=read(),m=read(),q=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	for(int i=1;i<=n;i++) sum1[i]=sum1[i-1]+(i%2==1?1:-1)*a[i];
	for(int i=1;i<=n;i++) sum2[0]=sum2[0]+(i%2==0?1:-1)*b[i];
	for(int i=1;i<=m-n;i++) sum2[i]=-sum2[i-1]-b[i]+b[i+n]*(n%2==0?1:-1);//ans=min(ans,sum2[i]);
	for(int i=0;i<=m-n;i++) vec.push_back(sum2[i]);
	sort(vec.begin(),vec.end());
	cout<<qry()<<endl;
	for(int i=1;i<=q;i++) {
		int l=read(),r=read(),x=read();
		if((r-l)%2==0) {
			if(l%2==1) sum1[n]+=x;
			else sum1[n]-=x;
		}
		cout<<qry()<<"\n";
	}
	return 0;
}

#include<iostream> // /kt
#include<map>
#include<vector>
#include<algorithm>
#define p(x,y) make_pair(x,y)
#define int long long
using namespace std;
const int N=2e4+5,mod=1e9+7,inv2=(mod+1)/2,inv6=(mod+1)/6;
int T,n,m,k,t,ans,v;
int x[N],y[N];
map<pair<int,int>,int> mp;
vector<pair<int,int> > vv;
signed main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>T;
	while(T--){
		cin>>n>>m>>k>>t;
		mp.clear();
		v=0;
		for(int i=1;i<=t;i++){
			cin>>x[i]>>y[i];
			if(x[i]>1) v++;
			if(y[i]>1) v++;
			if(x[i]<n) v++;
			if(y[i]<m) v++;
			mp[p(x[i],y[i])]++;
		}
		int c=n*m-t,l=n*(m-1)+m*(n-1);
		for(int i=1;i<=t;i++){
			if(mp[p(x[i],y[i]+1)]) v--;
			if(mp[p(x[i]+1,y[i])]) v--;
		}
		int p=l%mod-v,C=c%mod;
		if(k==2){
			ans=(C*(C-1+mod)%mod*inv2%mod-p+mod)%mod;
			cout<<ans<<"\n";
			continue;
		}
		if(c<=2){
			cout<<0<<"\n";
			continue;
		}
		int val=(C*(C-1+mod)%mod*(C-2+mod)%mod*inv6%mod-p*(C-2+mod)%mod+mod)%mod;
		int r=n*(max(2ll,m)-2)+m*(max(2ll,n)-2)+4*(n-1)*(m-1);
		for(int i=1;i<=t;i++){
			if(x[i]>2) vv.push_back(p(x[i]-1,y[i]));
			if(x[i]>1&&x[i]<n) vv.push_back(p(x[i],y[i]));
			if(x[i]<n-1) vv.push_back(p(x[i]+1,y[i]));
		}
		sort(vv.begin(),vv.end());
		if(vv.size()) r--;
		for(int i=1;i<vv.size();i++){
			if(vv[i]!=vv[i-1]) r--;
		}
		vv.clear();
		for(int i=1;i<=t;i++){
			if(y[i]>2) vv.push_back(p(x[i],y[i]-1));
			if(y[i]>1&&y[i]<m) vv.push_back(p(x[i],y[i]));
			if(y[i]<m-1) vv.push_back(p(x[i],y[i]+1));
		}
		sort(vv.begin(),vv.end());
		if(vv.size()) r--;
		for(int i=1;i<vv.size();i++){
			if(vv[i]!=vv[i-1]) r--;
		}
		vv.clear();
		for(int i=1;i<=t;i++){
			if(x[i]<n&&y[i]<m) vv.push_back(p(x[i],y[i]));
			if(y[i]>1&&x[i]<n) vv.push_back(p(x[i],y[i]-1));
			if(x[i]>1&&y[i]<m) vv.push_back(p(x[i]-1,y[i]));
		}
		sort(vv.begin(),vv.end());
		if(vv.size()) r--;
		for(int i=1;i<vv.size();i++){
			if(vv[i]!=vv[i-1]) r--;
		}
		vv.clear();
		for(int i=1;i<=t;i++){
			if(x[i]>1&&y[i]>1) vv.push_back(p(x[i],y[i]));
			if(x[i]>1&&y[i]<m) vv.push_back(p(x[i],y[i]+1));
			if(y[i]>1&&x[i]<n) vv.push_back(p(x[i]+1,y[i]));
		}
		sort(vv.begin(),vv.end());
		if(vv.size()) r--;
		for(int i=1;i<vv.size();i++){
			if(vv[i]!=vv[i-1]) r--;
		}
		vv.clear();
		for(int i=1;i<=t;i++){
			if(x[i]<n&&y[i]>1) vv.push_back(p(x[i],y[i]));
			if(x[i]<n&&y[i]<m) vv.push_back(p(x[i],y[i]+1));
			if(y[i]>1&&x[i]>1) vv.push_back(p(x[i]-1,y[i]));
		}
		sort(vv.begin(),vv.end());
		if(vv.size()) r--;
		for(int i=1;i<vv.size();i++){
			if(vv[i]!=vv[i-1]) r--;
		}
		vv.clear();
		for(int i=1;i<=t;i++){
			if(x[i]>1&&y[i]<m) vv.push_back(p(x[i],y[i]));
			if(x[i]>1&&y[i]>1) vv.push_back(p(x[i],y[i]-1));
			if(y[i]<m&&x[i]<n) vv.push_back(p(x[i]+1,y[i]));
		}
		sort(vv.begin(),vv.end());
		if(vv.size()) r--;
		for(int i=1;i<vv.size();i++){
			if(vv[i]!=vv[i-1]) r--;
		}
		vv.clear();
		cout<<(val+r)%mod<<"\n";
	}
	return 0;
}

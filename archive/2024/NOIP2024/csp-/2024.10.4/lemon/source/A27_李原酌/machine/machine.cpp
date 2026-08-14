#include<iostream>
#include<cstdio>
#include<queue>
#include<vector>
#include<cstring>
#define int long long
using namespace std;
void fi(char *in="test.in",char *out="test.out"){freopen(in,"r",stdin);freopen(out,"w",stdout);ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}

const int N=2e6+10;
int a[N];
signed main(){
	fi("machine.in","machine.out");
//	fi();
	int n,q;
	cin>>n>>q;
	vector<pair<int,int>>met;
	memset(a,0xff,sizeof(a));
	while(q--){
		int t,l,r,x;
		cin>>t>>l;
		if(t==0)cin>>r>>x;
		else{
			if(a[l]==-1)cout<<"?"<<endl;
			else cout<<a[l]<<endl;
			continue;			
		}
		if(x==0){
			for(int i=l;i<=r;i++)a[i]=0;
			for(int i=0;i<met.size();i++){
				int l=met[i].first,r=met[i].second;
				int cnt=0,loc=0;
				for(int j=l;j<=r;j++){
					if(a[j]==-1)cnt++,loc=j;
				}
				if(cnt==1)a[loc]=1,met[i]=make_pair(0,0);
//				cout<<l<<" "<<r<<" "<<loc<<endl;
			}
		}
		else{
			int cnt=0,loc=0;
			for(int i=l;i<=r;i++){
				if(a[i]==-1)cnt++,loc=i;
			}
			if(cnt==1)a[loc]=1;
			else met.push_back(make_pair(l,r));
		}
//		for(int i=1;i<=n;i++)cout<<a[i]<<" ";
//		cout<<endl;
	}
}

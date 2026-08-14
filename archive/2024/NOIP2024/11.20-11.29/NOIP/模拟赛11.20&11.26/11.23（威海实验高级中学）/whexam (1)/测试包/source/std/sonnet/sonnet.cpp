#include<bits/stdc++.h>
#define IXcape cout<<endl;return 0
#define Venti cout<<"\nVenti!\n"
#define int long long
using namespace std;
const int V=5e3+10;
int cnt[4],a[V],dp[V][4][3],tmp[V][4][3];
int t,n,res,ans;

inline
int check(){
	if(cnt[2]==0&&cnt[0]!=0&&cnt[1]!=0){
		cout<<-1<<'\n';
		return 1;
	}
	if(cnt[0]==0||cnt[1]==0){
		cout<<0<<'\n';
		return 1;
	}
	return 0;
}

signed main() {
	freopen("sonnet.in","r",stdin);
	freopen("sonnet.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		memset(cnt,0,sizeof cnt);
		res=0;
	    cin>>n;
	    
		for(int i=0;i<n;i++){
		    cin>>a[i];
		    cnt[a[i]]++;
		}
		
		if(check()==1)
			continue;
			
		for(int i=0;i<n-1;i++)
		    if(a[i]==2&&a[i+1]==2)
		        res=1;
		        
		ans=min(cnt[0],cnt[1]);
		if(res==0)
			ans+=(a[0]!=2&&a[n-1]!=2);
			
		for(int j=0;j<=cnt[2];j++)
		    for(int res=0;res<=3;res++)
		        for(int la=0;la<=2;la++)
		            dp[j][res][la]=(res==3)?0:n;
		            
		for(int i=n-1;i>=0;--i){
			for(int j=0;j<=cnt[2];j++)
			    for(int res=0;res<=3;res++)
			        for(int la=0;la<=2;la++){
        				int ans=n;
        				if(a[i]==2){
        					if(j!=0)
								ans=min(ans,dp[j-1][res][2]-1);
        					ans=min(ans,dp[j][res][la]);
        				} 
						else{
        					if(la==a[i]||la==2) 
        						ans=min(ans,dp[j][res|(1<<a[i])][a[i]]);
        					else if(j!=0) 
        						ans=min(ans,dp[j-1][res|(1<<a[i])][a[i]]);
        					ans=min(ans,dp[j][res][la]+1);
        				}
        				tmp[j][res][la]=ans;
					}
			for(int j=0;j<=cnt[2];j++)
			    for(int res=0;res<=3;res++)
			        for(int la=0;la<=2;la++) 
				        dp[j][res][la]=tmp[j][res][la];
		}
		
		ans=min(ans,cnt[2]+dp[cnt[2]][0][2]);
		cout<<(ans>=n?-1:ans)<<'\n';
	}
	IXcape;
}

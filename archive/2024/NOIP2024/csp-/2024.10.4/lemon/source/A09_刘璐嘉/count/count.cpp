#include<bits/stdc++.h>
using namespace std;
const long long M=1e9+7;
long long T,n,m,k,t;
int no[25][25];
long long ksm(long long a,long long b){
	long long ans=1;
	while(b){
		if(b&1){
			ans=ans*a%M;
		}
		a=a*a%M;
		b>>=1;
	}
	return ans;
}
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout);
	cin>>T;
	while(T--){
		cin>>n>>m>>k>>t;
		int cnt=0;
		memset(no,0,sizeof no);
		for(int i=1;i<=t;i++){
			int x,y;
			cin>>x>>y;
			no[x][y]=1;
		}
		if(k==2&&n<=70){
			for(int x1=1;x1<=n;x1++){
				for(int y1=1;y1<=m;y1++){
					for(int x2=1;x2<=n;x2++){
						for(int y2=1;y2<=m;y2++){
							if(no[x1][y1]||no[x2][y2]) continue;
							if((x1==x2&&abs(y1-y2)<=1)||(y1==y2&&abs(x1-x2)<=1)) continue;
							cnt=(cnt+1)%M;
						} 
					}
				}
			}
			cout<<(cnt*ksm(2,1e9+5)%M+M)%M<<"\n";
			continue;
		}
		if(k==3&&n<=20){
			for(int x1=1;x1<=n;x1++){
				for(int y1=1;y1<=m;y1++){
					for(int x2=1;x2<=n;x2++){
						for(int y2=1;y2<=m;y2++){
							for(int x3=1;x3<=n;x3++){
								for(int y3=1;y3<=m;y3++){
									if(no[x1][y1]||no[x2][y2]||no[x3][y3]) continue;
									if((x1==x2&&abs(y1-y2)<=1)||(y1==y2&&abs(x1-x2)<=1)) continue;
									if((x2==x3&&abs(y2-y3)<=1)||(y2==y3&&abs(x2-x3)<=1)) continue;
									if((x3==x1&&abs(y3-y1)<=1)||(y3==y1&&abs(x3-x1)<=1)) continue;
									cnt++;
								} 
							}
						} 
					}
				}
			}
			cout<<(cnt*ksm(6,1e9+5)%M+M)%M<<"\n";
			continue;
		}
		if(t==0){
			if(k==2){
				cout<<((max(0ll,n-2)*max(0ll,m-2)%M*(n*m%M-5)%M+(max(0ll,n-2)*2%M+max(0ll,m-2)*2%M)%M*(n*m%M-4)%M+min(2ll,n)*min(2ll,m)*(n*m%M-3)%M)%M*ksm(2,1e9+5)%M+M)%M<<"\n";
			}
			continue;
		}
	}
	return 0;
} 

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
map<vector<int>,int> id;
vector<int>ed(10,0); 
int tot;
void work(int len,vector<int>v) {
	if(len==10) return ;
	if(id[v]==0) id[v]=++tot;
	for(int i=0;i<=ed[len];i++) {
		v[len]=i;
		work(len+1,v);
	}
}
const int N=1e5+5;
int frac[110],dp[N][110];
signed main(){
//	fil();
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) {
		ed[(c-48)]++;c=getchar();
	}
//	work(0,vector<int>(10,0));
	int m=read();
	frac[0]=1;
	for(int i=1;i<=10;i++){ 
	    frac[i]=frac[i-1]*(ed[i-1]+1);
	}
	dp[0][0]=1;
	for(int i=0;i<frac[10]-1;i++){
	    for(int j=(i==0);j<10;j++){
	        if((i%frac[j+1])/frac[j]<ed[j]){
	            for(int k=0;k<m;k++){
	                dp[i+frac[j]][(k*10+j)%m]+=dp[i][k];
	            }
	        }
	    }
	}
	int sum=0;
	for(int i=0;i<=100;i++) {
    	if(__gcd(i,m)==1) {
    		sum+=dp[frac[10]-1][i];
		}
	}
	cout<<sum<<endl;
	return 0;
}


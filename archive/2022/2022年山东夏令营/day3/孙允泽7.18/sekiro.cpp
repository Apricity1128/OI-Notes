#include<cstdio>
#include<iostream>
#include<stack>
#define ll long long
using namespace std;
const int N=3e6+100;
struct ENEMY{
	int x,l,r;
}en[N];
int T,n,cnt;
int lo[8010][8010];
stack <ENEMY> st;
int main(){
	freopen("sekiro.in","r",stdin);
	freopen("sekiro.out","w",stdout);
	cin>>T;
	while(T--){
		int sum=0,flag=0;
		int s=cnt+1;
		scanf("%d",&n);
		for(int i=1;i<=n;i++){
			cnt++;
			cin>>en[cnt].x>>en[cnt].l>>en[cnt].r;
		}
		for(int i=s;i<=cnt;i++){
			for(int j=s;j<=cnt;j++){
				if(i==j) continue ;
				if(en[j].x>en[i].r) break;
				if(en[j].x>=en[i].l){
					lo[i][j]=1;
					st.push(ENEMY{0,i,j});
					if(lo[j][i]){
						sum++;
						if(sum>=2){
							cout<<"No"<<endl;
							flag=1;
							break;
						}
					}
				}
			}
			if(flag) break;
		}
		int q=1;
		if(!flag) cout<<"Yes"<<endl;
		while(!st.empty()){
			q++;
			ENEMY g=st.top();
			lo[g.l][g.r]=0;
			st.pop();
		}
	}
	return 0;
}

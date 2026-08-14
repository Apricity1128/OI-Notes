#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=30+100;
struct node{
	int x,y;
};
int a[N],qz[N];
char b[N][N];
int main(){
//	freopen("shuhui.in","r",stdin);
//	freopen("shuhui.out","w",stdout);
	int n,m;
	cin>>n>>m;
	
	char x;
	node st;
	int k=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			cin>>x;
			b[i][j]=x;
			if(x=='B') {
				
			}
			if(x=='S') {
				st=(node){i,j
				}	;
			}	
			if(x>='1'&&x<='9') k++;
		}
	}
	for(int i=1;i<=k;i++) cin>>a[i];
	for(int i=1;i<=m;i++) {
		qz[i]=qz[i-1];
		if(b[2][i]>='1'&&b[2][i]<='9')  qz[i]+=a[b[2][i]-'1'+1];
	}
	if(st.x==2) {
		int s=st.y,l=1,r=m;
		while(s--&&s>=1){
			if(b[2][s]=='B'){l=s+1;
				break;
			} 
		}
		while(s++&&s<=m){
			if(b[2][s]=='B'){			
				r=s-1;	
				break;
			} 
		}
		int ans=0;
		for(int i=l;i<st.y;i++) {
			for(int j=st.y+1;j<=r;j++) {
				if((b[2][i]=='O'||b[2][i]=='S')) {
					if((b[2][j]=='O'||b[2][j]=='S')){
//						cout<<qz[j]<<endl;
						ans=max(ans,qz[j]-qz[i-1]-((j-i)*2+6));
					}
				}
			}
		}
		for(int i=l;i<st.y;i++) {
			if((b[2][i]=='O'||b[2][i]=='S')) {
				ans=max(ans,qz[st.y]-qz[i-1]-(2+st.y-i)*2);
			}
		}
		for(int i=st.y+1;i<=r;i++) {
			if((b[2][i]=='O'||b[2][i]=='S')) {
				ans=max(ans,qz[i]-qz[st.y]-(2+i-st.y)*2);
			}
		}
		cout<<ans<<endl;
	}else{
		cout<<0<<endl;
	}
	return 0;
}
/*
3 20
OOOOOOOOOOOOOOOOOOOO
OOBO4OBO73OOS52OBO61
OOOOOOOOOOOOOOOOOOOO
11 9 3 15 12 4 1000


ans=-30+1039=1009
//-22  + 1024
*/

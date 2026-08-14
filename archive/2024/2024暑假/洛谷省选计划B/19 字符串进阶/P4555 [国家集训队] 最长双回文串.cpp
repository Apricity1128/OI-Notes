#include <bits/stdc++.h>
#define ll long long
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
const int N=2e5+500;
char s[N],t[N];
int R[N];
int pos[N],qi[N],zh[N];
int main(){
//	fil();
	scanf("%s",t+1); {
//		cout<<(t+1)<<endl;
		int n=strlen(t+1);
		int m=0;
		s[0]='!',s[m=1]='#';
		int posn=0; 
		for(int i=1;i<=n;i++) {
			s[++m]=t[i],pos[m]=i;
			s[++m]='#';
		}
		for(int i=1;i<=m;i++) R[i]=0;
		s[m+1]='?';	
		cout<<s<<endl;	
		int c=0,r=0;
		for(int i=1;i<=m;i++) {
			R[i]=(r<i?1:min(r-i+1,R[2*c-i]));
			while(s[i+R[i]]==s[i-R[i]]) R[i]++;
			L[i]=i-R[i]+1;
			t.update(1,1,)
			if(s[i]=='#') {
				qi[pos[i-1]-R[i]/2+1]=max(qi[pos[i-1]-R[i]/2+1],R[i]-1);
				zh[pos[i-1]+R[i]/2]=max(zh[pos[i-1]+R[i]/2],R[i]-1);
			}else{
				qi[pos[i]-(R[i]-1)/2]=max(qi[pos[i]-(R[i]-1)/2],R[i]-1);
				zh[pos[i]+(R[i]-1)/2]=max(zh[pos[i]+(R[i]-1)/2],R[i]-1);
			}
			if(i+R[i]-1>r) {
				for(int j=r+1;j<=i+R[i]-1;j++) {
					zh[j]=j-i+1;
				}
				c=i,r=i+R[i]-1;
			}
		}
		for(int j=1;j<=m;j++) {
			cout<<s[j]<<" ";
		}
		cout<<endl;
		for(int j=1;j<=m;j++) {
			cout<<zh[j]<<" ";
		} 
		cout<<endl;
		int ans=0;
		for(int i=1;i<=n;i++) {
			cout<<qi[i]<<endl;
			ans=max(ans,qi[i]+qi[i+qi[i]]);
		}
		cout<<ans<<endl;
	}
	
	return 0;
}


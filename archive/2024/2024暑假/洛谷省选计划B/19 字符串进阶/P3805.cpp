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
const int N=3e7+5;
char t[N],s[N];
int R[N];
void manacher() {
	scanf("%s",t+1);
	int n=strlen(t+1);
	int m=0;
	s[0]='!',s[m=1]='@';
	for(int i=1;i<=n;i++) {
		s[++m]=t[i],s[++m]='@';
	}
	s[m+1]='?';
	int c=0,ans=0,r=0;
	for(int i=1;i<=m;i++) {
		//init:R[1]=1;
		R[i]=(r<i?1:min(R[c*2-i],r-i+1));
		while(s[i-R[i]]==s[i+R[i]]) R[i]++;
		ans=max(ans,R[i]-1); //-1
		if(i+R[i]-1>r) c=i,r=i+R[i]-1; //-1
	}
	cout<<ans<<endl;
} 
int main(){
//	fil();
	manacher();
	return 0;
}


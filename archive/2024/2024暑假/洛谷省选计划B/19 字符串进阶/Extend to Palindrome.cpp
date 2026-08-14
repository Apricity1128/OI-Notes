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
int main(){
//	fil();
	while(~scanf("%s",t+1)) {
//		cout<<(t+1)<<endl;
		int n=strlen(t+1);
		int m=0;
		s[0]='!',s[m=1]='#';
		int posn=0; 
		for(int i=1;i<=n;i++) {
			s[++m]=t[i],s[++m]='#';
		}
		for(int i=1;i<=m;i++) R[i]=0;
		s[m+1]='?';		
		int c=0,r=0;
		for(int i=1;i<=m;i++) {
			R[i]=(r<i?1:min(r-i+1,R[2*c-i]));
			while(s[i+R[i]]==s[i-R[i]]) R[i]++;
			if(i+R[i]-1>r) {
				c=i,r=i+R[i]-1;
				if(r==m) {
					posn=i;
					cout<<(t+1);
					if(s[i]=='#') {
						for(int j=i-R[i];j>=1;j--) {
							if(s[j]!='#') cout<<s[j];
						}
					}else{
						for(int j=i-R[i];j>=1;j--) {
							if(s[j]!='#') cout<<s[j];
						}
					}
					cout<<endl;
					break;
				}
			} 
		}
	}
	return 0;
}


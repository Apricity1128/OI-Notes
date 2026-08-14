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
	freopen("4.in","r",stdin);
	freopen("dict.out","w",stdout);
}
const int N=120;
char s[N][N];
int cnt[N];
void work() {
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",s[i]+1);
//		cout<<(s[i]+1)<<"\n";
	}
	sort(s[1]+1,s[1]+1+m);
	for(int i=2;i<=n;i++) {
		int tag=-1,tagc=0;
		for(int j=1;j<=26;j++) cnt[j]=0;
		for(int j=1;j<=m;j++) cnt[s[i][j]-'a'+1]++;
		for(int j=1;j<=m;j++) {
			for(int k=s[i-1][j]-'a'+2;k<=26;k++) {
				if(cnt[k]>=1) {
					tag=j,tagc=k;break;
				}
			}
			cnt[s[i-1][j]-'a'+1]--;
			if(cnt[s[i-1][j]-'a'+1]<0) {
				break;
			}
		}
		if(tag==-1) return puts("No"),void();
		for(int j=1;j<=26;j++) cnt[j]=0;
		for(int j=1;j<=m;j++) cnt[s[i][j]-'a'+1]++;
		
		for(int j=1;j<tag;j++) {
			s[i][j]=s[i-1][j];cnt[s[i][j]-'a'+1]--;
		}
		s[i][tag]=tagc+'a'-1;
//		cout<<tag<<"\n";
		for(int j=tag+1;j<=m;j++) {
			for(int k=1;k<=26;k++) {
				if(cnt[k]>0) {
					s[i][j]=k+'a'-1;cnt[k]--;break;
				} 
			}
		}
//		cout<<(s[i]+1)<<"\n";
	}
	puts("Yes");
	return ;
}
signed main(){
//	fil();
	int T=read();
	for(int i=1;i<=T;i++) {
//		cout<<i<<"\n";
		work();
	}
	return 0; 
}



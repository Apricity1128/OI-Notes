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
	freopen("chess2.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1e5+500;
char s[N];
void work() {
	int k=read();
	scanf("%s",s+1);
	int n=strlen(s+1),sb=0,sw=0,ans=0;
	for(int i=1;i<=n;i++) {
		sb+=(s[i]=='B');
		sw+=(s[i]=='W');
	}
	if(abs(sb-sw)>1) return puts("-1"),void();
	if(k==0) {
		if(sb==sw+1) {
			int cnt=0;
			for(int i=1;i<=n;i++) {
				if(s[i]=='B'&&(i%2==0)) {
					cnt++;
				}
			}
			cout<<cnt<<endl;
		}else if(sw==sb+1) {
			int cnt=0;
			for(int i=1;i<=n;i++) {
				if(s[i]=='W'&&(i%2==1)) {
					cnt++;
				}
			}
			cout<<cnt<<endl;
		}else {
			int cnt=0,ans1=0,ans2=0;
			for(int i=1;i<=n;i++) {
				if(s[i]=='B'&&(i%2==0)) {
					cnt++;
				}
			}
			ans1=cnt;cnt=0;
			for(int i=1;i<=n;i++) {
				if(s[i]=='W'&&(i%2==1)) {
					cnt++;
				}
			}
			cout<<min(ans1,cnt)<<endl;
		}
		return ;
	}
	if(sb==sw+1) {
		int cnt=0;
		for(int i=1;i<=n;i++) {
			if(s[i]=='B') {
				cnt++;
				ans+=abs(i-2*cnt+1);
			}
		}
		cout<<ans<<endl;
	}else if(sw==sb+1) {
		int cnt=0;
		for(int i=1;i<=n;i++) {
			if(s[i]=='W') {
				cnt++;
				ans+=abs(i-2*cnt+1);
			}
		}
		cout<<ans<<endl;
	}else {
		int cnt=0,ans1=0,ans2=0;
		for(int i=1;i<=n;i++) {
			if(s[i]=='B') {
				cnt++;
				ans1+=abs(i-2*cnt+1);
			}
		}
		cnt=0;
		for(int i=1;i<=n;i++) {
			if(s[i]=='W') {
				cnt++;
				ans2+=abs(i-2*cnt+1);
			}
		}
		cout<<min(ans1,ans2)<<endl;
	}
}
int main(){
//	fil();
	int T=read();
	while(T--) work(); 
	return 0;
}


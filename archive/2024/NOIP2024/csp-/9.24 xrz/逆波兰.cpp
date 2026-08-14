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
const int N=5e5+50;
char s[N];
int a[N],cnt,f[N][2];
const int mod=1e4+7;
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2)%mod;s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
signed main(){
	//fil();
	int n=read();
	scanf("%s",s+1);
	stack<int>s1,s2;
	s[0]='(';s[n+1]=')';
	for(int i=0;i<=n+1;i++) {
		st.push(s[i]);
		if(s[i]==')') {
			cnt++;
			while(!st.empty()) {
				char c=st.top();st.pop();
				a[cnt].push(c);
				if(c=='(') {
					break;		
				}
			}
			st.push(cnt);
		}
	}
	while(1) {
		while(!a[x].empty()) {
			
		}
	}
	
	for(int i=1;i<=n;i++) {
		if(s[i]=='*') {
			if(s[i-1]!='*') {
				cnt++;				
			}
			a[cnt]++;
		}
	}
	int ans=1;
	for(int i=1;i<=cnt;i++) {
		f[i][1]=1;
		f[i][0]=(ksm(2,a[i]+1)-1+mod)%mod;
		ans=ans*f[i][0]%mod;
	}
	cout<<ans<<endl;
	return 0;
}


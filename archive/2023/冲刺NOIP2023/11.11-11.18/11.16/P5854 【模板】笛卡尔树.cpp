#include<bits/stdc++.h>
using namespace std;
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
using namespace std;
#define re register int 
#define il inline
const int inf=1e9;
char buf[1<<23],*p1=buf,*p2=buf,obuf[1<<23],*O=obuf;
il int read(){
	char c=getchar();int z=0,f=1;
	while(c!='-'&&(c>'9'||c<'0')) c=getchar();
	if(c=='-') f=-1,c=getchar();
	while(c>='0'&&c<='9') z=(z<<1)+(z<<3)+(c^48),c=getchar();
	return z*f;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int N=1e7+55;
int ls[N],rs[N];
int a[N];
stack<int>st;
int main() {
	int n=read();
	st.push(0);
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		while(!st.empty()) {
			if(a[st.top()]>a[i]) {
				ls[i]=st.top();st.pop();
			}else{
				break;
			}
		}
		rs[st.top()]=i;
		st.push(i);
	}
	long long ans1=0,ans2=0;
	for(int i=1;i<=n;i++) {
		ans1=(ans1^(i*(ls[i]+1ll)));
		ans2=(ans2^(i*(rs[i]+1ll)));
	}
	cout<<ans1<<" "<<ans2<<endl;
	return 0;
}


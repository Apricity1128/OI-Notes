#include <bits/stdc++.h>
using namespace std;
#define int long long

int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("aminusb.in","r",stdin);
	freopen("aminusb.out","w",stdout);
}
const int N=4e7+100;
string a,b;
int nxt[N],n;
void zfunc(){
	int len=b.size();
	int p=0,k=1,l;
	nxt[0]=n;
	while(p+1<n&&b[p]==b[p+1]) p++;
	nxt[1]=p;
	for(int i=2;i<len;i++) {
		p=k+nxt[k]-1;
		l=nxt[i-k];
		if(i-k+l-1<nxt[k]-1) nxt[i]=l;
		else {
			int j=max(0ll,p-i+1);
			while(i+j<len&&b[i+j]==b[j]) j++;
			nxt[i]=j;
			k=i;
		}
	}
}
signed main(){
	//fil();
	getline(cin,a);
	getline(cin,b);
//	scanf("%s",a);
//	scanf("%s",b);
	n=b.size();
	b+="#";
	b+=a;
	zfunc();
	
//	cout<<b<<endl;
	int ans=0;
	for(int i=0;i<n;i++) {
		ans=(ans^((i+1)*(nxt[i]+1)));
	}
	cout<<ans<<endl;
	ans=0;
	for(int i=n+1;i<b.size();i++) {
//		cout<<b[i];
		ans=(ans^((i-n)*(nxt[i]+1)));
	}
	cout<<ans;
	return 0;
}


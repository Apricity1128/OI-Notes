#include <bits/stdc++.h>
#define ull unsigned long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();	
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("classic.in","r",stdin);
	freopen("classic.out","w",stdout);
}
const int N=5e5+5,B=2e5+1;
ull ha[N],mi[N],hb[N];
struct node{
	int l,r,L,R;
}ask[N];
ull has(int l,int r) {
	return ha[r]-ha[l-1]*mi[r-l+1];
}
ull hbs(int l,int r) {
	return hb[r]-hb[l-1]*mi[r-l+1];
}
char sa[N],sb[N];
int a[N],b[N];
int main() {
	fil();
	scanf("%s",sa);
	scanf("%s",sb);
	int n=strlen(sa),m=strlen(sb);
	for(int i=B;i<=B+n-1;i++) a[i]=sa[i-B]-'a'+1;
	for(int i=B;i<=B+m-1;i++) b[i]=sb[i-B]-'a'+1;;
	int q;
	cin>>q;
	int cnt=0,l=B,L=B,r=B+n-1,R=B+m-1;
	while(q--) {	
		int op=read();
		if(op==5) ask[++cnt]=node{l,r,L,R};
		else  {
			char c;scanf("%c+1",&c);
			if(op==1) a[--l]=c-'a'+1;
			if(op==2) a[++r]=c-'a'+1;
			if(op==3) b[--L]=c-'a'+1;
			if(op==4) b[++R]=c-'a'+1;
		}
	}

	mi[0]=1;
	for(int i=1;i<=B*2;i++) mi[i]=mi[i-1]*131ull;
	for(int i=l;i<=r;i++) {
		ha[i]=ha[i-1]*131ull+a[i];
	}
	for(int i=L;i<=R;i++) {
		hb[i]=hb[i-1]*131ull+b[i];
	}
	for(int i=1;i<=cnt;i++) {
		int l=ask[i].l,r=ask[i].r,L=ask[i].L,R=ask[i].R;
		int len=R-L+1,ans=0;
		for(int j=l;j+len-1<=r;j++) {
			if(has(j,j+len-1)==hbs(L,R)) {
				ans++;
			}
		}
		printf("%d\n",ans);		
	}
	return 0;
}


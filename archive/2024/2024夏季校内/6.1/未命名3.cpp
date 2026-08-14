#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double
#define pb push_back
#define fi first
#define se second
#define mcpy(x,y) memcpy(x,y,sizeof(y))
#define mem(x,v) memset(x,v,sizeof(x))

#define gc getchar()
inline int read(){
	int x=0; char s=gc;
	while(!isdigit(s))s=gc;
	while(isdigit(s))x=x*10+s-'0',s=gc;
	return x;
}

ld ksm(ld a,int b){
	ld s=1; while(b){
		if(b&1)s=s*a;
		b>>=1,a=a*a;
	} return s;
}

const int N=1e5+5;
const int S=30+5;
const ld eps=1e-10;

int n,p,hd,tl,tr[N],s[N];
char str[N][S];
ld f[N],l;

ld cal(int i,int j){return ksm(abs(s[j]-s[i]-l),p);}
ld val(int i,int j){return f[i]+cal(i,j);}

struct tuple{
	int j,l,r;
}d[N];
void print(int x){
	if(!x)return;
	print(tr[x]);
	for(int i=tr[x]+1;i<=x;i++)cout<<(str[i]+1)<<(i==x?'\n':' ');
}

void solve(){
	cin>>n>>l>>p,l++;
	for(int i=1;i<=n;i++){
		scanf("%s",str[i]+1);
		s[i]=s[i-1]+strlen(str[i]+1)+1;
	} d[hd=tl=1]={0,1,n};
	for(int i=1;i<=n;i++){
		while(hd<tl&&d[hd].r<i)hd++; d[hd].l=i;
		int j=d[hd].j; tr[i]=j,f[i]=f[j]+cal(j,i);
		while(hd<tl&&val(i,d[tl].l)<=val(d[tl].j,d[tl].l))tl--;
		int l=d[tl].l,r=d[tl].r+1;
		while(l<r){
			int mid=l+r>>1;
			if(val(i,mid)<=val(d[tl].j,mid))r=mid;
			else l=mid+1;
		} if(l<=n)d[tl].r=l-1,d[++tl]={i,l,n};
		cout<<i<<" "<<hd<<" "<<tl<<endl;
/*
1
4 9 2
brysj,
hhrhl.
yqqlm,
gsycl.
*/
	} if(f[n]-eps>1e18)puts("Too hard to arrange");
	else cout<<(ll)(f[n])<<endl,print(n);
	puts("--------------------");
}
int main(){
	int t; cin>>t;
	while(t--)solve();
	return 0;
}

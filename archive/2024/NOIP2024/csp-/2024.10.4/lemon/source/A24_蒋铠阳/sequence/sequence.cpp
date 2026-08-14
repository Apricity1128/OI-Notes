#include<bits/stdc++.h>
using namespace std;
namespace IO{
    char buf[1<<20],*p1,*p2;
    #define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)
    template<typename T> inline static void read(T &x){x=0;int f=1;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=(x*10)+(ch^48);ch=getchar();}if(f==-1) x=-x;}
    template<typename T,typename ...Args> inline static void read(T& x,Args& ...args){read(x);read(args...);}
    template<typename T> inline static void write(char c,T x){T p=x;if(!p) putchar('0');if(p<0){putchar('-');p=-p;}int cnt[105],tot=0;while(p){cnt[++tot]=p%10;p/=10;}for(int i=tot;i>=1;i--){putchar(cnt[i]+'0');}putchar(c);}
    template<typename T,typename ...Args> inline static void write(const char c,T x,Args ...args){write(c,x);write(c,args...);}
}using namespace IO;
#define ll long long
#define endl '\n'
#define F(i,x,y) for(int i=(x);i<=(y);++i)
#define Fo(i,x,y) for(int i=(x);i>=(y);--i)
#define fin(a) freopen(#a".in","r",stdin)
#define fout(a) freopen(#a".out","w",stdout)
const int N=2e6+10;
int n,lg[N];
int pre[N],a[N],f[N][23];
int s[N],top;
inline int q1(int l,int r){
	int len=lg[r-l+1];
	return max(f[l][len],f[r-(1<<len)+1][len]);
}
inline int solve(int a[]){
	top=0;
	memset(pre,0,sizeof(pre));
	for(int i=1;i<=n;++i){
		f[i][0]=i-a[i]-1;
		while(top&&a[s[top]]<a[i]) top--;
		pre[i]=s[top];
		a[++top]=i;
	}
	for(int j=1;j<=21;++j){
		for(int i=1;i+(1<<j)-1<=n;++i){
			f[i][j]=max(f[i][j-1],f[i+(1<<(j-1))][j-1]);
		}
	}
	int ans=-1;
	for(int i=1;i<=n;++i) ans=max(ans,q1(pre[i]+1,i)+a[i]-i);
	return ans;
}
signed main(){
	fin(sequence);
	fout(sequence);
	read(n);
	lg[0]=-1;
	for(int i=1;i<=n;++i){
		read(a[i]);
		lg[i]=lg[i>>1]+1;
	}
	int ans1=solve(a);
	reverse(a+1,a+1+n);
	int ans2=solve(a);
	write('\n',max(ans1,ans2));
	return 0;
} 

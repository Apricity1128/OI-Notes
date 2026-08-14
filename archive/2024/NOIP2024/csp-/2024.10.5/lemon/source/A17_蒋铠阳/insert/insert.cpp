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
const int N=5e6+10;
int n,m;
ll A,a[N],c[N],ans;
ll sum[N],tot[N];
int q[N],h,t,v[N],cnt;
#define fin(a) freopen(#a".in","r",stdin)
#define fout(a) freopen(#a".out","w",stdout)
signed main(){
   fin(insert);
   fout(insert);
    read(n,m,A);
    for(int i=1;i<=n;++i) read(a[i]);
    h=1,t=0;
    for(int i=1;i<=n;++i){
        while(h<=t&&a[i]>a[q[t]]) t--;
        q[++t]=i;
        while(h<=t&&i-q[h]>=m) h++;
        if(i>=m){
            c[q[h]]++;
            v[++cnt]=q[h];
            ans+=a[q[h]];
        }
    }
    ll res1=0,res2=0;
    for(int i=1,x,y;i<=n;++i){
        ll tmp=0;
        if(c[i]<m){
            tmp=-a[i]*c[i];
            x=A,y=a[i];
            if(x>y) swap(x,y);
            tmp+=(c[i]+1)*y;
        }
        res1=max(res1,tmp);
    }
    for(int i=1;i<=cnt;++i){
        if(a[v[i]]<=A){
            sum[i]=sum[i-1]+a[v[i]];
            tot[i]=tot[i-1]+1;
        }
        // cout<<i<<" "<<sum[i]<<" "<<tot[i]<<endl;
    }
    int t=min(m-1,cnt);
    for(int i=t;i<=cnt;++i){
        // cout<<i<<endl;
        ll tmp=-(sum[i]-sum[i-t]);
        tmp+=(tot[i]-tot[i-t]+1)*A;
        if(tmp>res2){
            res2=tmp;
            // cout<<tmp<<" "<<i<<endl;
        }
        res2=max(res2,tmp);
    }
    // cout<<ans<<" "<<res1<<" "<<res2<<endl;
    write('\n',ans+max(res1,res2));
    return 0;
}

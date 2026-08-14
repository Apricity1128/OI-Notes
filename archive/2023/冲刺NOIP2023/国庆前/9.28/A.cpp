#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<map>
#include<set>
#include<queue>
#include<vector>
#define IL inline
#define re register
#define LL long long
#define ULL unsigned long long
#define debug printf("Now is %d\n",__LINE__); 
using namespace std;

template<class T>inline void read(T&x)
{
    char ch=getchar();
    int fu;
    while(!isdigit(ch)&&ch!='-') ch=getchar();
    if(ch=='-') fu=-1,ch=getchar();
    x=ch-'0';ch=getchar();
    while(isdigit(ch)){x=x*10+ch-'0';ch=getchar();}
    x*=fu;
}
inline int read()
{
	int x=0,fu=1;
    char ch=getchar();
    while(!isdigit(ch)&&ch!='-') ch=getchar();
    if(ch=='-') fu=-1,ch=getchar();
    x=ch-'0';ch=getchar();
    while(isdigit(ch)){x=x*10+ch-'0';ch=getchar();}
    return x*fu;
}
int G[55];
template<class T>inline void write(T x)
{
    int g=0;
    if(x<0) x=-x,putchar('-');
    do{G[++g]=x%10;x/=10;}while(x);
    for(int i=g;i>=1;--i)putchar('0'+G[i]);putchar(' ');
}
int n;
int a[500010];
int kmp[500010],gkd[500010];
int ans;
int L[500010];
int sze;
int main()
{
	freopen("interval.in","r",stdin);
	freopen("interval.out","w",stdout);
	n=read();
	for(re int i=1;i<=n;i++) a[i]=read(),kmp[i]=i;
	for(re int i=1,l,r;i<=n;i++)
	{
		for(l=i-1,r=i+1;l>0;l--)
		{
			if(a[l]<a[i]||a[l]%a[i]) break;
			l=kmp[l];
			r=max(r,gkd[l]);
		}
		l++;
		kmp[i]=l;
		for(;r<=n;r++)	{
			if(a[r]<a[i]||a[r]%a[i]) break;
		}
		r--;
		gkd[i]=r;
		if(r-l>ans)
		{
			ans=r-l;
			sze=0;
		}
		if(r-l==ans&&L[sze]!=l)
		{
			L[++sze]=l;
		}
	}
	printf("%d %d\n",sze,ans);
	for(int i=1;i<=sze;i++)
	{
		write(L[i]);
	}
	return 0;
}


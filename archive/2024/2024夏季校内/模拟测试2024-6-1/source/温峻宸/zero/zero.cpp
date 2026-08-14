#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>

#include<queue>
#include<stack>
#include<map>
#include<set>
#include<deque>
#include<vector>
#include<bitset>

#include<cassert>
#include<cstdlib>
#include<complex>
#include<ctime>

#define p1(x) wr(x,' ')
#define p2(x,y) wr(x,' '),wr(y,'\n')
#define p3(x,y,z) wr(x,' '),wr(y,' '),wr(z,'\n')
#define p4(x,y,z,i) wr(x,' '),wr(y,' '),wr(z,' '),wr(i,'\n')
#define p5(x,y,z,i,j) wr(x,' '),wr(y,' '),wr(z,' '),wr(i,' '),wr(j,'\n')
#define pf(x) printf("%f\n",x)
#define pa(a,nn,n) {for(int ____=(nn),___=(n);____<=___;____++)wr(a[____]);puts("");}
#define paa(a,nn,mm,n,m) {for(int ____=(nn),______=(mm),_______=(n),________=(m);____<=_______;____++){for(int _____=______;_____<=________;_____++)wr(a[____][_____]);puts("");}}
#define cout std::cout
#define _ putchar('\n');
#define __ putchar(' ');

#define fi first
#define se second
#define pb push_back
#define pt putchar
#define mk std::make_pair
#define pii std::pair<int,int>
#define db double
#define ll long long
#define ull unsigned long long
#define DBG printf("DBG! line:%d func:%s\n",__LINE__,__FUNCTION__);
#define CLOSE ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define infile(x)  freopen(x,"r",stdin);
#define outfile(x) freopen(x,"w",stdout);


#define ft for(int i=(h[u]),v=(to[i]);(i);i=(nxt[i]),v=(to[i]))
#define min(i,j) (std::min((i),(j)))
#define cmin(i,j) (i)=min((i),(j))
#define max(i,j) (std::max((i),(j)))
#define cmax(i,j) (i)=max((i),(j))
#define swap(x,y) (std::swap(x,y))
#define f(i,j,k) for(register int i=(j),K=(k);i<=(K);i++)
#define F(i,j,k,l) for(register int i=(j);k;l)
#define uf(i,j,k) for(register int i=(k),J=(j);i>=(J);i--)
#define mem(t,v) memset((t),v,sizeof(t))
#define rand(i,j) ((rnd()%((j)-(i)+1))+(i))

#define md (1000000007)
#define eps (1e-8)
#define inf (0x3f3f3f3f)
void pc(char *s) {for(int i=1,j=(strlen(s+1));i<=(j);i++)putchar(s[i]);puts("");}
int rea(char *s){int tot=1;char ch = getchar();while(ch==' '||ch=='\n'||ch==0)ch=getchar();while(ch!=' '&&ch!='\n'&&ch!=0){s[tot++]=ch;ch=getchar();}return tot-1;}
void re(ll &x){x=0;bool f=0;char ch=getchar();while(ch<48||ch>57){if(ch==45)f=1;ch=getchar();}while(ch>=48&&ch<=57){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}if(f)x=-x;return ;}int nu[30];
void wr(ll x,char p=' '){register int tot=1;if(x<0)putchar('-'),x=-x;nu[1]=x%10;x=x/10;for(;x;x=x/10)nu[++tot]=x%10;for(;tot;--tot)putchar(nu[tot]+'0');putchar(p);return ;}
ll qpow(ll a,ll k) {ll s=1;for(;k;k>>=1,a=a*a%md)if(k&1)s=s*a%md;return s;}
//using namespace std;
const int N = 1e3+10,M=5e5+10;
ll n,a[N][2],dp[N][N],s[N][2],b[N][3];
//int sum(int i,int j,int ii,int jj){
//	ii--;jj--;
//	return s[i][j]-s[i][jj]-s[ii][j]+s[ii][jj];
//}
int main(){
	infile("zero.in");
	outfile("zero.out");
	
	re(n);
	f(j,0,1)f(i,1,n)re(a[i][j]),s[i][j]=a[i][j]+s[i-1][j];
	/*
	f(i,1,n){
		dp[i]=dp[i-1];
		// -----
		//
		int j1=0,j2=0;
		uf(j,1,i)if(s[i][0]-s[j-1][0]==0){cmax(dp[i],dp[j-1]+1);j1=j;break;}
		uf(j,1,i)if(s[i][1]-s[j-1][1]==0){cmax(dp[i],dp[j-1]+1);j2=j;break;}
		uf(j,1,i)if(s[i][0]-s[j-1][0]+s[i][1]-s[j-1][1]==0){cmax(dp[i],dp[j-1]+1);}
		if(j1&&j2)cmax(dp[i],dp[min(j1,j2)-1]+2);
//		wr(dp[i]);
	}
	*/
	f(k,0,1)f(i,1,n)uf(j,1,i)
				if(s[i][k]-s[j-1][k]==0){b[i][k]=j;break;}
	
	f(i,1,n)uf(j,1,i)if(s[i][0]-s[j-1][0]+s[i][1]-s[j-1][1]==0){b[i][2]=j;break;}
	
	f(i1,1,n)f(i2,1,n){
		int j1=b[i1][0],j2=b[i2][1];
//		j1=0;
//		j2=0;
//		uf(j,1,i1)if(s[i1][0]-s[j-1][0]==0){j1=j;break;}
//		uf(j,1,i2)if(s[i2][1]-s[j-1][1]==0){j2=j;break;}
		dp[i1][i2]=max(dp[i1-1][i2],dp[i1][i2-1]);
		if(j1)cmax(dp[i1][i2],dp[j1-1][i2]+1);
		if(j2)cmax(dp[i1][i2],dp[i1][j2-1]+1);
		if(j1&&j2)cmax(dp[i1][i2],dp[j1-1][j2-1]+2);
		
		if(i1==i2)
			if(b[i1][2])cmax(dp[i1][i1],dp[b[i1][2]-1][b[i1][2]-1]+1);
			
//			uf(j,1,i1)if(s[i1][0]-s[j-1][0]+s[i1][1]-s[j-1][1]==0){cmax(dp[i1][i1],dp[j-1][j-1]+1);break;}
//		p3(i1,i2,dp[i1][i2]);
	}
	wr(dp[n][n]);
	return 0;
}
/*
6
0 0 1 -1 1 -1
1 1 -2 -1 1 0
*/

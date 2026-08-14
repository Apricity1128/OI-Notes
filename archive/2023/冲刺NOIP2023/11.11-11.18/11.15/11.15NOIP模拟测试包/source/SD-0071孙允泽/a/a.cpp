#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
#include<unordered_map>
#define int long long
#define ull unsigned long long
using namespace std;
inline int read(){
	int x=0; char ch=getchar();
	while(ch<'0'||ch>'9') ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x;
}
const int N=1e5+10;
const int base=2333;
int a[90][N];
int cnt=0;
int n,s,m,k;
ull h[N];
// int a[N];
int b[N];
void work(int i){
	for(int j=1;j<=n;j++) h[i]=h[i]*base+b[j],a[j][i]=b[j];
}
unordered_map <ull,int > mp;
void file(){
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
signed main(){
	file();
	n=read(); s=read(); m=read(); k=read();
	for(int i=1;i<=n;i++) b[i]=read();
	work(++cnt);
	while(1){
		swap(b[s],b[m]);
		for(int i=1;i<=n;i++) b[i-1]=b[i];
		b[n]=b[0];
		work(++cnt);
		if(++mp[h[cnt]]>=2){
			cnt--;
			break ;
		}
	}
	//cout<<cnt<<'\n';
	k=(k)%(cnt-1)+1;
	for(int i=1;i<=n;i++) cout<<a[i][k]<<" ";
	cout<<'\n';
	return 0;
}

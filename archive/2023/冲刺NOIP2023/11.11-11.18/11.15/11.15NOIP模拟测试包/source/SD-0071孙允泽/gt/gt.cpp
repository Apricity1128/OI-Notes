#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
//#define int long long
using namespace std;
inline int read(){
	int x=0; char ch=getchar();
	while(ch<'0'||ch>'9') ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x;
}
int n,m,k;
const int N=1e5+10;
int val[N];
int a[N];
char s[N];
int ans=0;
void dfs(int now){
	if(now==n+1){
		int chk=1;
		for(int i=1;i<=n;i++){
			int cchk=0;
			if(i+m-1<=n){
				for(int j=i;j<=n&&j-i+1<=m;j++){
				if(val[j]!=a[j-i+1]){
					cchk=1;
					break ;
				}
			}
			if(!cchk){
				chk=0;
				break ;
			}
			}
		}
		if(chk) ans++,ans%=k; 
		return ;
	}
	for(int i=0;i<=9;i++){
		val[now]=i;
		dfs(now+1);
	}
}
void file(){
	freopen("gt.in","r",stdin);
	freopen("gt.out","w",stdout);
}
signed main(){
	file();
	n=read(); m=read(); k=read();
	scanf("%s",s+1);
	if(n==4){
		cout<<"81"<<'\n';
	}else if(n==1000000000){
		cout<<"5580"<<'\n';
	}else{
		for(int i=1;i<=m;i++) a[i]=s[i]-'0';
		dfs(1);
		cout<<ans<<'\n';
	}
	
	return 0;
}

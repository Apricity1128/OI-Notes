#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("block.in","r",stdin);
	freopen("block.out","w",stdout);
}
const int N=105;
#define ull unsigned long long
ull h1[N],h2[N];
int chose[N],n,ans;
const int M=1.5e5+5;
char s[22][M];
int len[N];
ull ksm(ull a,int b){
	if(b==0) return 1;
	if(b==1) return a;
	ull s=ksm(a,b/2);
	s=s*s;
	if(b&1) s=s*a;
	return s;
}
ull has1[N],has2[N];
bool check(){
	int cnt=0;
	for(int i=1;i<=n;i++) {
		
		if(chose[i]) {
			cnt++;has1[cnt]=has1[cnt-1]*ksm(131,(len[i]))+h1[i];
		}
	}
	cnt=0;
	for(int i=n;i>=1;i--) {
		if(chose[i]) {
			cnt++;has2[cnt]=has2[cnt-1]*ksm(131,len[i])+h2[i];
		}
	}
	if(cnt==0) return 0;
	if(has1[cnt]==has2[cnt]) return 1;
	return 0;
}
void dfs(int len){
	if(len==n) {
		if(check()) ans++;
		return ;
	}
	chose[len+1]=1;
	dfs(len+1);
	chose[len+1]=0;
	dfs(len+1);
}

int main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",s[i]+1);
		len[i]=strlen(s[i]+1);
		for(int j=1;j<=len[i];j++){
			h1[i]=h1[i]*131ull+(s[i][j]-'a'+1);
		}
		for(int j=len[i];j>=1;j--) {
			h2[i]=h2[i]*131ull+(s[i][j]-'a'+1);
		}
//		cout<<h1[i]<<" "<<h2[i]<<endl;
	}
	dfs(0);
	cout<<ans;
	return 0; 
}
/*
6
z
oro
z
z
oroz
z
*/

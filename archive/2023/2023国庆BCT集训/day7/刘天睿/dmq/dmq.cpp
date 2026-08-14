#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("dmq.in","r",stdin);
	freopen("dmq.out","w",stdout);
}
const int N=550;
int q[N];
//bool cmp(node a,node b){
//	return a.w<b.w;
//}
bool look[N];
bool diao[N];
#define db double 
int n,m,k;
//db dfs2(int pos){
//	for(int i=pos;i<=n;i++) {
//		if(look[i]) {
//			diao[i]=0;
//			dfs2()
//			diao[i]=1;
//			dfs2()
//			return ;
//		} 
//	}
//}
//void dfs1(int a,int b){
//	if(b==k) {
//		dfs2();
//		for(int i=1;i<=n;i++) cout<<look[i]<<" ";
//		cout<<endl; 
//		return ;
//	}
//	if(a==n) return ;
//	look[a+1]=1;
//	dfs1(a+1,b+1);
//	look[a+1]=0;
//	dfs1(a+1,b);
//	
//}
int main(){
	fil();
	n=read(),m=read(),k=read();
	int tag=1;
	for(int i=1;i<=n;i++) {
		q[i]=read();
		if(i>=2) if(q[i]!=q[i-1]) tag=0;
	}
		db res=1;
		for(int i=1;i<=n;i++) {
			res=res*(q[i]*1.0000/1e5);
		}
		printf("%.10lf",res);
	return 0;
}


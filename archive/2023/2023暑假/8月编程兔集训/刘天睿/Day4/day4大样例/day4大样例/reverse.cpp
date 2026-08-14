#include <bits/stdc++.h>
using namespace std;
const int N=5e5+100;
const int INF=0x7ffffff;
int a[N],val[N],ch[N][2],fa[N],cnt[N],siz[N],tag[N];
int n,m,root,tot=0;
void push_up(int p){
	siz[p]=siz[ch[p][0]]+siz[ch[p][1]]+cnt[p];
}
int getf(int x){
	return ch[fa[x]][1]==x;
}
void rotate(int x){
	int y=fa[x],k1=getf(x),z=fa[y],k2=getf(y);
	if(k1==0){
		ch[y][0]=ch[x][1];
		fa[ch[x][1]]=y;
		ch[x][1]=y,fa[y]=x;
		ch[z][k2]=x,fa[x]=z;
	}else{
		ch[y][1]=ch[x][0],fa[ch[x][0]]=y;
		ch[x][0]=y,fa[y]=x;
		ch[z][k2]=x,fa[x]=z;
	}
	push_up(y);
	push_up(x);
}
void splay(int x,int goal){
	if(!goal) root=x;
	while(fa[x]!=goal){
		int y=fa[x],z=fa[y];
		if(z!=goal){
			if(getf(x)==getf(y)) rotate(y);
			else rotate(x);
		}
		rotate(x);
	}
}
int build(int l,int r,int f){
	if(l>r) return 0;
	int mid=(l+r)/2;
	int x=++tot;
	fa[x]=f,val[x]=mid,cnt[x]=1,ch[x][0]=build(l,mid-1,x),ch[x][1]=build(mid+1,r,x);
	push_up(x);
	return x;
}
void push_down(int p){
	tag[p]=0;
	tag[ch[p][0]]^=1;
	tag[ch[p][1]]^=1;
	swap(ch[p][0],ch[p][1]);
}
int kth(int k){
	int p=root;
	while(1){
		if(tag[p])push_down(p);
		int v=ch[p][0];
		if(siz[v]+1<k)k-=(siz[v]+1),p=ch[p][1];
		else{
			if(siz[v]<k) return p;
			else p=v;
		}
	}
}
void turn(int l,int r){
	int x=l-1,y=r+1;
	x=kth(x),y=kth(y);
	splay(x,0);splay(y,x);
	tag[ch[y][0]]^=1;
}
void dfs(int p){
	if(!p) return ;
	if(tag[p])push_down(p);
	dfs(ch[p][0]);
	if(val[p]!=0&&val[p]!=n+1) {
		char x=a[val[p]];
//		cout<<char(a[val[p]]);
		putchar(x);
//		printf("%c ",);
	} 
	dfs(ch[p][1]);
}
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
char c[N];
void fil(){
	freopen("reverse.in","r",stdin);
//	freopen("reverse.out","w",stdout);
}
int main(){
	fil();
	scanf("%s",c+1);
	n=strlen(c+1);
	for(int i=1;i<=n;i++)a[i]=c[i];
	root=build(0,n+1,0);
	m=read();
	for(int i=1;i<=m;i++){
		int r=read();
		turn(1+1,r+1);
	}
	dfs(root);
	return 0;
}

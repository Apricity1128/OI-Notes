#include<bits/stdc++.h>
//#pragma GCC optimze(2)
#define inf 2000000000
#define lson rt<<1
#define rson rt<<1|1
using namespace std;
int a[2000005];
int l[2000005],r[2000005];
//stack<int>stk;
int tr[2000005<<2];
inline void update(int rt,int l,int r,int x,int k){
	if(l==r)return tr[rt]=k,void();
	int mid=l+r>>1;
	if(x<=mid)update(lson,l,mid,x,k);
	else update(rson,mid+1,r,x,k);
	tr[rt]=max(tr[lson],tr[rson]);
}inline int query(int rt,int l,int r,int x,int y){
	if(x<=l&&r<=y)return tr[rt];
	int mid=l+r>>1,ans=-inf;
	if(x<=mid)ans=max(ans,query(lson,l,mid,x,y));
	if(y>mid)ans=max(ans,query(rson,mid+1,r,x,y));
	return ans;
}
inline int read(){
	int a=0;
	char ch=getchar();
	while(ch>'9'||ch<'0')ch=getchar();
	while('0'<=ch&&ch<='9')a=a*10+ch-48,ch=getchar();
	return a; 
}int stk[2000005];
inline int top(){return stk[0];}
inline bool empty(){return stk[0]==0;}
inline void pop(){--stk[0];}
inline void push(int t){stk[++stk[0]]=t;}
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	int n=read();
	for(int i=1; i<=n; i++){
		a[i]=read();
		while(!empty()&&a[top()]<a[i]){
			r[top()]=i-1;
			pop();
		}push(i);
	}while(!empty()){
		r[top()]=n;
		pop();
	}for(int i=n; i>=1; i--){
		while(!empty()&&a[top()]<a[i]){
			l[top()]=i+1;
			pop();
		}push(i);
	}while(!empty()){
		l[top()]=1;
		pop();
	}int ans=-1;
	push(1),update(1,1,n,1,-a[1]+1);
	for(int i=2; i<=n; i++){
		while(!empty()&&a[top()]>a[i]){
			update(1,1,n,top(),-inf);
			pop();
		}push(i);
		update(1,1,n,i,-a[i]+i);
		ans=max(ans,query(1,1,n,l[i],i)+a[i]-i-1);
	}while(!empty())pop();
	for(int i=1; i<=(n<<2); i++)tr[i]=-inf;
	push(n),update(1,1,n,n,-a[n]-n);
	for(int i=n-1; i>=1; i--){
		while(!empty()&&a[top()]>a[i]){
			update(1,1,n,top(),-inf);
			pop();
		}push(i);
		update(1,1,n,i,-a[i]-i);
		ans=max(ans,query(1,1,n,i,r[i])+a[i]+i-1);
	}cout<<ans;
	return 0;
}/*
6
5 2 4 2 8 8

ar-r-al+l-1;
al+l-ar-r-1;
*/


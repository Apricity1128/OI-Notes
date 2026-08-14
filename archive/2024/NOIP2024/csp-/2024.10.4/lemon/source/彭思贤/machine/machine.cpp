#include<iostream>
#include<iomanip>
#include<cmath>
#include<cstdio>
#include<algorithm>
#include<string>
#include<cstring>
#include<vector>
#include<map>
#include<queue>
#include<stack>
#define ll long long
#define N 500005
#define inf 0x3f3f3f3f3f3f3f3f
using namespace std;
int n,q,t,l,r,x;
queue<int> ql,qr;
struct node{
	int v,lazy;
}tr[N*4],tag[N*4];
void pushup(int root){
	tr[root].v=tr[root*2].v+tr[root*2+1].v;
	return;
}
void build(int root,int l,int r){
	//cout<<root<<" "<<l<<" "<<r<<endl;
	if(l==r){
		tr[root].v=1;
		tr[root].lazy=0;
		return;
	}
	int mid=(l+r)/2;
	build(root*2,l,mid);
	build(root*2+1,mid+1,r);
	pushup(root);
}
void pushdown(int root,int l,int r){
	int la=tr[root].lazy;
	if(la==0){
		return;
	}
	tr[root*2].v=0;
	tr[root*2+1].v=0;
	tr[root*2].lazy=-1;
	tr[root*2+1].lazy=-1;
	tr[root].lazy=0;
}
void update(int root,int pl,int pr,int l,int r){
	if(l<=pl&&pr<=r){
		tr[root].v=0;
		tr[root].lazy=-1;
		return;
	}
	pushdown(root,pl,pr);
	int mid=(pl+pr)/2;
	if(l<=mid){
		update(root*2,pl,mid,l,r);
	}
	if(r>=mid+1){
		update(root*2+1,mid+1,pr,l,r);
	}
	pushup(root);
	return;
}
int query(int root,int pl,int pr,int l,int r){
	if(l<=pl&&pr<=r){
		return tr[root].v;
	}
	pushdown(root,pl,pr);
	int mid=(pl+pr)/2;
	int ans=0;
	if(l<=mid){
		ans=ans+query(root*2,pl,mid,l,r);
	}
	if(r>=mid+1){
		ans=ans+query(root*2+1,mid+1,pr,l,r);
	}
	return ans;
}
//********************************************************
void pushup1(int root){
	tag[root].v=tag[root*2].v+tag[root*2+1].v;
	return;
}
void pushdown1(int root,int l,int r){
	int la=tag[root].lazy;
	if(la==0){
		return;
	}
	int mid=(l+r)/2;
	tag[root*2].v=mid-l+1;
	tag[root*2+1].v=r-mid;
	tag[root*2].lazy=1;
	tag[root*2+1].lazy=1;
	tag[root].lazy=0;
}
void update1(int root,int pl,int pr,int l,int r){
	if(l<=pl&&pr<=r){
		tag[root].v=pr-pl+1;
		tag[root].lazy=1;
		return;
	}
	pushdown1(root,pl,pr);
	int mid=(pl+pr)/2;
	if(l<=mid){
		update1(root*2,pl,mid,l,r);
	}
	if(r>=mid+1){
		update1(root*2+1,mid+1,pr,l,r);
	}
	pushup1(root);
	return;
}
int query1(int root,int pl,int pr,int l,int r){
	if(l<=pl&&pr<=r){
		return tag[root].v;
	}
	pushdown1(root,pl,pr);
	int mid=(pl+pr)/2;
	int ans=0;
	if(l<=mid){
		ans=ans+query1(root*2,pl,mid,l,r);
	}
	if(r>=mid+1){
		ans=ans+query1(root*2+1,mid+1,pr,l,r);
	}
	return ans;
}
void check_ag(){
	int len=ql.size();
	for(int i=1;i<=len;i++){
		int l=ql.front();
		int r=qr.front();
		ql.pop();
		qr.pop();
		if(query1(1,1,n,l,r)==r-l&&query(1,1,n,l,r)==1){
			update1(1,1,n,l,r);
		}
		else{
			ql.push(l);
			qr.push(r);
		}
	}
	return;
}
int main(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	scanf("%d %d",&n,&q);
	build(1,1,n);
//	for(int i=1;i<=q;i++){
//		cin>>t>>l>>r;
//		if(t==1){
//			update1(1,1,n,l,r);
//		}
//		else{
//			for(int i=1;i<=n;i++){
//				cout<<query1(1,1,n,i,i)<<" ";
//			}
//			cout<<endl;
//		}
//	}
	while(q--){
		scanf("%d",&t);
		if(t==0){
			scanf("%d %d %d",&l,&r,&x);
			if(x==0){
				update(1,1,n,l,r);
				update1(1,1,n,l,r);
				check_ag();
			}
			else{
				if(query1(1,1,n,l,r)==r-l&&query(1,1,n,l,r)==1){
					update1(1,1,n,l,r);
				}
				else{
					ql.push(l);
					qr.push(r);
				}
			}
		}
		else{
			scanf("%d",&x);
			int a=query(1,1,n,x,x);
			int b=query1(1,1,n,x,x);
			if(a==0){
				putchar('0');
				putchar('\n');
			}
			else if(a==1){
				if(b==1){
					putchar('1');
					putchar('\n');
				}
				else{
					putchar('?');
					putchar('\n');
				}
			}
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}

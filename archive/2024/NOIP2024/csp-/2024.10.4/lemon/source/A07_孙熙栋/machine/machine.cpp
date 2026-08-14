#include<bits/stdc++.h>
#define ll long long
#define rd read()
#define for_(a,b,c) for(int a=b;a<=c;++a)
using namespace std;
	int n,q;
	const int N=5e5+10;
	int a[N];
	struct node{
		int l,r;
	}e[N];int tot;
	int s[N],ss[N];
	struct node_{
		int op,l,r,x;
	}w[N];
	inline ll read(){ll d=0,f=0;char ch=getchar();while(ch>'9'||ch<'0'){if(ch=='-')f=1;ch=getchar();}while(ch>='0'&&ch<='9'){d=(d<<1)+(d<<3)+ch-'0';ch=getchar();}return f?-d:d;}
int main(){
	/*
	6 9
	0 4 5 0 1 5 1 6 0 4 6 1 1 6 0 2 5 1 0 2 2 0 1 3 1 2
	*/
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
	n=rd,q=rd;
	for_(i,1,n)a[i]=2;
	while(q--){
		int op=rd;
		if(op==0){
			int l=rd,r=rd,x=rd;
			if(x==0){
				for_(i,l,r)a[i]=0;
			}
			else{
				e[++tot].l=l,e[tot].r=r;
				for_(i,l,r){
					if(a[i])a[i]=3;
				}
			}
		}
		else{
			int x=rd;
			if(a[x]==0){
				cout<<0<<endl;continue;
			}
			if(a[x]==2){
				cout<<'?'<<endl;continue;
			}
			if(a[x]==1){
				cout<<1<<endl;continue;
			}
			memset(s,0,sizeof(s));
			for_(i,1,n)s[i]=s[i-1]+(a[i]==0),ss[i]=ss[i-1]+(a[i]==0||a[i]==1);
			for_(i,1,tot){
				int l=e[i].l,r=e[i].r;
				if(s[r]-s[l-1]==r-l+1-1&&ss[r]-ss[l-1]==r-l+1-1){
					for_(j,l,r)if(a[j]!=0)a[j]=1;
				}
			}
			if(a[x]==1)cout<<1<<endl;
			else cout<<'?'<<endl;
		}
	}
//	bool flag=true;
//	bool youyi=false;
//	int p=1;
//	for_(i,1,q){
//		int op=rd;
//		if(op==0){
//			int l=rd,r=rd,x=rd;
//			w[++tot]=(node_){0,l,r,x};
//			if(x==1){
//				if(!youyi)p=tot-1;
//				youyi=true;
//			}
//			if(youyi&&x==0)flag=false;
//		}
//		else{
//			p=tot;
//			int x=rd;
//			w[++tot]=(node_){1,0,0,x};
//		}
//	}
//	if(flag){
//		for_(i,1,p){
//			if(w[i].op==0){
//				c[w[i].l]++,c[w[i].r+1]--;
//			}
//		}
//	}
	
	
	
	
	
	
	
	return 0;
}

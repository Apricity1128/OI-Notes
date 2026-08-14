#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
struct SEG{
	struct node{
		int val,ls,rs;
	};
	node tree[N*4];
	#define ls(x) tree[x].ls
	#define rs(x) tree[x].rs
	#define MID int mid=
	int modify(int pre,int p,int l,int r,int x,int k){
		if(!p) p=++cnt;
		tree[p]=tree[pre];
		tree[p].val++;
		if(l==r) {
			return p;
		}
		MID;
		
	}
}; 
int main(){
//	fil();

	return 0;
}


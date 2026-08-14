#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
struct SEG{
	int tree[N*4],htree[N*4],tag1[N*4],htag1[N*4],tag2[N*4],htag2[N*4];
	#define MID int mid=l+r>>1;
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	inline void push_up(int p){
		tree[p]=max(tree[ls(p)],tree[rs(p)]);
		htree[p]=max(htree[ls(p)],htree[rs(p)]);
		return;
	}
	void push_down(int p,int l,int r){
		tag1[ls(p)]+=tag1[p],tag1[rs(p)]+=tag1[p];
		if()
		htag1[ls(p)]=max(htag1[ls(p)],tree[ls(p)]+htag1[p]);
		htag2[rs(p)]=max(htag1[rs(p)],tree[rs(p)]+htag1[p]);
		else{
			
		}
		if(tag2)
		
	} 
	void 
}; 
int main(){

	return 0;
}



#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n;
const int N=2e6+100;
int a[N],b[N],cf[N];
vector<int>pos1,pos2;
void update(int l,int r,int k){
	cf[r+1]-=k;
	cf[l]+=k;
}
void fil(){
	freopen("stick.in","r",stdin);
	freopen("stick.out","w",stdout);
}
int main(){
	fil();
	n=read();
	pos1.push_back(0);
	pos2.push_back(0);
	for(int i=1;i<=n;i++) {
		a[i]=read();
		if(a[i]==1) pos1.push_back(i);
	}
	for(int i=1;i<=n;i++) {
		b[i]=read();
		if(b[i]==1) pos2.push_back(i);
	}
	pos1.push_back(n+1);
	pos2.push_back(n+1);
	for(int i=1;i<min(pos1.size(),pos2.size());i++) {
		//0-pos
		int len1=pos1[i]-pos1[i-1],len2=pos2[i]-pos2[i-1];
		for(int j=pos1[i-1];j<pos1[i];j++) {
			update(j+pos2[i-1],j+pos2[i]-1,1);
		}
		//
	}	
	int ans=0;
	for(int i=0;i<=2*n;i++) {
		ans+=cf[i];
		printf("%d ",ans);
	}
	return 0;
}


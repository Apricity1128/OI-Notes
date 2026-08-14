#include<iostream>
#include<cstdio>
#include<map>
#include<cstring>
#include<set>
#define re register
#define ll long long 
using namespace std;
const int finf=-1044266559;
int n,m;
int x;
int a[10000005];
int cnt;
bool bj=1,bs=1;
struct node{
	int v,pos;
}q[10000005];
int l,r;
ll ans=0;
int  minn=0x3f3f3f3f;
void work(int i){
		if(a[i]!=0) return;
  	//cout<<"pos"<<i<<endl;
  	a[i]=x;
  	ll sum=0;
  	int countq=0; 
  	int j;
  	l=1,r=0;
  	for( j=0;j<=2*n;++j){
  	//	cout<<"A"<<a[j]<<endl;
  		if(countq==m) break;
  		if(a[j]==0){
  			continue;
		  }
       	while(l<=r&&q[r].v<a[j]) r--;
       //	cout<<l<<" "<<r<<" "<<q[r].v<<" "<<a[j]<<endl;
       	q[++r]={a[j],j};
       	countq++;
       //	 cout<<j<<" "<<countq<<endl;
	  }
	 // cout<<"ed"<<q[l].v<<" "<<j<<endl;
	  sum+=(ll)q[l].v;
	for(j;j<=2*n;++j){
		if(a[j]==0){
			cnt++;
			continue;
		}
	//	cout<<j<<" "<<q[l].pos<<" "<<cnt<<" ";
	if(j!=i)	while(l<=r&&(j-q[l].pos)/2+(i>q[l].pos&&i<j)>=m) l++;
	else 	while(l<=r&&(j-1-q[l].pos)/2+(i>q[l].pos&&i<=j)>=m) l++;
		while(l<=r&&q[r].v<a[j]) r--;
		q[++r]={a[j],j};
		sum+=(ll)q[l].v;
	//	cout<<q[l].v<<endl;
	}
	ans=max(ans,sum);
	a[i]=0;
}
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
  scanf("%d%d%d",&n,&m,&x);
  for(re int i=1;i<=2*(n-1)+1;i+=2){
  	//cout<<"//"<<i<<" "<<finf<<endl;
  	scanf("%d",&a[i]);
  	minn=min(minn,a[i]);
  	if(i-2>=1&&a[i]<a[i-2]) bj=0;
  	if(i-2>=1&&a[i]>a[i-2]) bs=0;
  }
  if(x<=minn){
  	work(a[1]<a[2*(n-1)+1]?2*n:0);
  	printf("%lld\n",ans);
  	return 0;
  }
  if(bj){
  	work(n*2);
  	printf("%lld\n",ans);
  	return 0;
  } 
  if(bs){
  	work(0);
  	printf("%lld\n",ans);
  	return 0;
  }
  for(re int i=0;i<=2*n;++i){
     work(i);
  }
  printf("%lld\n",ans);
	return 0;
} 
/*
1767056083619104
1767056083619104
*/

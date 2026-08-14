#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("q.in","r",stdin);
	freopen("q.out","w",stdout);
}
const int N=1e5+100;
#define db double
int X,Y,n;
bool eq(db x,db y){
	return fabs(x-y)<=1e-9;
}
db calc(db x,db y){
	db xx=X,yy=Y;
	if(eq(xx,x)) return 0;
	db k1=(yy-y)/(xx-x);
//	cout<<(xx-x)<<"#"<<k1<<endl;
	return k1;	
}

struct node{
	int h,x;
	db k1,k2;
}lin[N];
bool cmp(node a,node b){
	if(a.h==b.h) return a.x<b.x;
	return a.h>b.h;
}
bool pan(int x,int y) {
	bool tag2=0,tag1=0;
	if(lin[y].k2<0) {
		if(!(0<lin[x].k2&&lin[x].k2<lin[y].k2)) tag2=1;
	}else if(lin[y].k2==0) {
		if(lin[x].k2>=0) tag2=1;
	}else {
		if((0<lin[x].k2&&lin[x].k2<lin[y].k2)) tag2=1;
	}
	
	if(lin[y].k1<0) {
		if((0<lin[x].k1&&lin[x].k1<lin[y].k1)) tag1=1;
	}else if(lin[y].k1==0) {
		if(lin[x].k1<=0) tag1=1;
	}else {
		if(!(0<lin[x].k1&&lin[x].k1<lin[y].k1)) tag1=1;
	}
	return (tag1&&tag2);
}
int main(){
	fil();
	n=read(),X=read(),Y=read();
	for(int i=1;i<=n;i++) {
		db u=read();
		int v=read();
		db l=read();
		lin[i].h=v,lin[i].k1=calc(u,v),lin[i].k2=calc(u+l,v);
		lin[i].x=u;
	}
	int ans=0;
	sort(lin+1,lin+1+n,cmp);
	for(int i=1;i<=n;i++) {
		int tag=1;
//		cout<<i<<" "<<lin[i].h<<" "<<lin[i].k1<<" "<<lin[i].k2<<endl;
		for(int j=1;j<i;j++) {
			if(pan(i,j)){ //i有被j挡住 
//				cout<<lin[j].h<<"! "<<lin[i].h<<endl;
				tag=0;
				break;
			} 
		}
		if(tag==0) ans++;
	}
	cout<<n-ans;
	return 0;
}


#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("maya.in","r",stdin);
	freopen("maya.out","w",stdout);
}
int q,n;
int a[30];
int ds[11]={0,23040000000,1152000000,57600000,2880000,144000,7200,360,20,1};
struct date{
	int y,m,d;
};
int month[13]={0,31,28,31,30,31,30,31,31,30,31,30,31};
bool run(int x) {
	if(x<0) x=-(x+1);
	if(x%400==0||(x%100!=0&&x%4==0)) return 1;
	else return 0;
}
const int DD=146097;
date pre1[1137143],pre2[DD+10];
signed main(){
//	fil();
	date x={-3114,8,11};
	pre1[0]=x;
	for(int i=1;i;i++) {
		x.d++;
		if(x.d==month[x.m]+1) {
			x.m++;
			x.d=1;
			if(x.m==13) {
				x.y++;
				x.m=1;
				if(x.y==0) {
					break;
					x.y++;
				}
				if(run(x.y)) month[2]=29;
				else month[2]=28;
			}
		}
		pre1[i]=x;
	}
	x={1,1,1};
	month[2]=28;
	for(int i=0;i<DD;i++) {
		pre2[i]=x;
		x.d++;
		if(x.d==month[x.m]+1) {
			x.m++;
			x.d=1;
			if(x.m==13) {
				x.y++;
				x.m=1;
				if(run(x.y)) month[2]=29;
				else month[2]=28;
			}
		}
	}
	int q=read();
while(q--) {
	n=9;
	int sum=0;
	for(int i=1;i<=n;i++) {
		a[i]=read();
		sum+=a[i]*ds[i];
	}
	if(sum<1137143) {
		printf("%lld %lld %lld BC\n",pre1[sum].d,pre1[sum].m,-pre1[sum].y);
	}else{
		sum-=1137143;
		int yy=sum/DD;
		int D=sum%DD;
		yy=yy*400+pre2[D].y;
		printf("%lld %lld %lld\n",pre2[D].d,pre2[D].m,yy);
	}
} 
	return 0;
}


#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("t1.in","r",stdin);
//	freopen("huan.out","w",stdout);
}
const int N=1e6+100;
bool tag[N];
int main(){
	fil();
	int n=read(),m=read(),p=read();
	double t=(p*1.0/1e5),y=1.0-t;
	double ans=0;
	int id1=0,id2=0,idd1,idd2;
	int pos=(n-m+1)/2;
	for(int i=1;i<=m;i++) tag[pos+i-1]=1;
			double len=0,val=0;
			for(int i=1;i<=n;i++) {
				if(tag[i]){
					val=val+(2.0000*len+1.00000);
					len=len+1.00000;
				
				}else{
					val=val*y+(val+2.000*len+1.0000)*t;
					len=(len+1.00000)*t;

				}
			}
			if(val-ans>1e-10) {
				ans=val;
			}
			
		
		printf("%.9lf\n",ans);
		
//	}
	return 0;
}


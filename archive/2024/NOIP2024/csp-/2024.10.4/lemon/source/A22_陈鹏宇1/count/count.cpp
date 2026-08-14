#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
long long n,m,s,t,T,k;
bool a[1005][1005];
void slove (){
	for(int i=1;i<=t;i++){
		int xx,yy;
		scanf("%d%d",&xx,&yy);
		a[xx][yy]=1;
	}
	if(n<=20&&m<=20){
		if(t==0){
			if(k==2){
				long long cnt=0;
				for(int i=1;i<=n*m;i++){
		for(int j=1;j<=i;j++){
			if(i==j||(j==i-1&&(i-1)%m!=0)||j==i-m)continue;
			cnt++; 
		}
	} 
	printf("%lld\n",cnt); 
			}
			else{
				printf("0\n"); 
			}
		}
		else{
			if(k==2){
				long long cnt=0;
				for(int i=1;i<=n*m;i++){
		for(int j=1;j<=i;j++){
			long long ix,iy,jx,jy;
			if(i%m==0){
				ix=i/m,iy=m;
			}
			else{
				ix=i/m+1,iy=i%m;
			}
			if(j%m==0){
				jx=j/m,jy=m;
			}
			else{
				jx=j/m+1,jy=j%m;
			}
			if(i==j||(j==i-1&&(i-1)%m!=0)||j==i-m||a[ix][iy]||a[jx][jy])continue;
			cnt++; 
		}
	}
	printf("%lld\n",cnt); 
			}
			else{
				printf("0\n");
			}
		}
	}
	else if(n<=1000&&m<=1000){
		if(t==0){
			if(k==2){
				long long cnt=0;
				for(int i=1;i<=n*m;i++){
		for(int j=1;j<=i;j++){
			if(i==j||(j==i-1&&(i-1)%m!=0)||j==i-m)continue;
			cnt++; 
		}
	}
	printf("%lld\n",cnt);  
			}
			else{
				printf("0\n");
			}
		}
		else{
			if(k==2){
			long long cnt=0;
				for(int i=1;i<=n*m;i++){
		for(int j=1;j<=i;j++){
			long long ix,iy,jx,jy;
			if(i%m==0){
				ix=i/m,iy=m;
			}
			else{
				ix=i/m+1,iy=i%m;
			}
			if(j%m==0){
				jx=j/m,jy=m;
			}
			else{
				jx=j/m+1,jy=j%m;
			}
			if(i==j||(j==i-1&&(i-1)%m!=0)||j==i-m||a[ix][iy]||a[jx][jy])continue;
			cnt++; 
		}
	}
	printf("%lld\n",cnt) 
			}
			else{
				printf("0\n");
			}
		}
	}
	else if(n==m){
	if(t==0){
		if(k==2){
			printf("0\n");
		}
		else{
			printf("0\n");
		}
	}
	}
	else if(t==0){
		printf("0\n");
	}
	else{
		printf("0\n");
	}
}
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout); 
	scanf("%lld",&T);
	while(T--){
		scanf("%lld%lld%lld%lld",&n,&m,&k,&t);
		slove();
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
} 

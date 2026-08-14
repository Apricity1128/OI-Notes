#include<bits/stdc++.h>
#define maxn 20010
#define mod 1000000007
using namespace std;
__int128 n,m,k,t,T;
struct node{
	int x,y;
}a[maxn];
__int128 rd(){
	__int128 s=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch<='9'&&ch>='0'){
		s=(s<<3)+(s<<1)+ch-'0';
		ch=getchar();
	}
	return s*f;
}
void write(__int128 x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9)write(x/10);
	putchar(x%10+'0');
}
int main(){
	freopen("count.in","r",stdin);
	freopen("count.out","w",stdout); 
	T=rd();
	while(T--){
		n=rd();m=rd();k=rd();t=rd();
		for(int i=1;i<=t;i++){
			scanf("%d%d",&a[i].x,&a[i].y);
		}
		if(n*m<k){
			printf("0\n");
			continue;
		}
		if(k==2){
			__int128 s1=(n-1)*m;
			__int128 s2=n*(m-1);
			__int128 s3=(n*m)*(n*m-1)/2;
			__int128 ans=(s3-(s1+s2));
			ans%=mod;
			write(ans);
			puts("");
		}
		if(k==3){
			__int128 s1=(n-1)*m%mod;
			__int128 s2=(m-1)*n%mod;
			__int128 s3=((n*m)*(n*m-1))%mod*(n*m-2)/6;
			__int128 s4=((n*(m-2))%mod+4*(n-1)*(m-1)%mod+(n-2)*m%mod)%mod;
			__int128 ans=s3%mod-(s1+s2)*(n*m-2)%mod+s4+mod;
			ans%=mod;
			write(ans);
			puts("");
		}
	}
	return 0;
}

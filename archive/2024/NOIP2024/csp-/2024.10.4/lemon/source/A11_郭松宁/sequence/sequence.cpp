#include<bits/stdc++.h>
#define maxn 2000010
using namespace std;
int a[maxn],n;
int q1[maxn],q2[maxn];
int ans=0;
int rd(){
	int s=0,f=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')f=-1;
		ch=getchar(); 
	}
	while(ch<='9'&&ch>='0'){
		s=(s<<3)+(s<<1)+ch-'0';
		ch=getchar();
	}
	return s*f;
}
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	n=rd();
	for(int i=1;i<=n;i++){
		a[i]=rd();
	}
	int r1=0;//维护最小值 
	int r2=0;//维护最大值 
	for(int i=1;i<=n;i++){
		while(r1>0){
			if(a[q1[r1]]>a[i])
				--r1;
			else{
				if(a[i]-a[q1[r1]]<i-q1[r1])
					--r1;
				else break;
			}
		}
		q1[++r1]=i;
		while(r2>0){
			if(a[q2[r2]]<a[i])
				--r2;
			else{
				if(a[q2[r2]]-a[i]<i-q2[r2])
					--r2;
				else break;
			}
		}
		q2[++r2]=i;
		//cout<<q1[1]<<' '<<q2[1]<<endl;
		int len=abs(q2[1]-q1[1])+1;
		ans=max(ans,a[q2[1]]-a[q1[1]]-len);
	}
	printf("%d",ans);
	return 0;
}

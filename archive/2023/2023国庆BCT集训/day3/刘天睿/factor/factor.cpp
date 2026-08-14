#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("factor.in","r",stdin);
	freopen("factor.out","w",stdout);
}
const int N=1e6+100;
int prime[N];
bool p[N];
bool isprime(int x){
	for(int i=2;i*i<=x;i++) {
		if(x%i==0) return false;
	}
	return true;
}
int s[N],n;
int main(){
	fil();
	int m=read(),q=read();
	int cnt=0;
	p[2]=1;
	memset(p,1,sizeof p);
	for(int i=2;i<=N-100;i++) {
		if(p[i]) prime[++cnt]=i;
		for(int j=1;j<=cnt&i*prime[j]<=N-100;j++) {
			p[i*prime[j]]=0;
			if(i%prime[j]==0) break;
		} 
	}
	for(int i=1;i*i<=m;i++) {
		if(p[i]&&m%i==0) {
			int j=m;
			while(1) {
				s[++cnt]++;
				j/=i;
				if(j%i!=0) break;
			}
		}
		if(i*i!=m) {
			int ii=m/i;
			if(isprime(ii)&&m%ii==0) {
				int j=m;
				while(1) {
					s[++cnt]++;
					j/=ii;
					if(j%ii!=0) break;
				}
			}
		}
	}
	for(int i=1;i<=n;i++) {
		
	}
	for(int i=1;i<=n;i++) {
			
	}
	
	return 0;
}


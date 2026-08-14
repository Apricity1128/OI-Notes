#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int p=1e9+7;
int ksm(int a,int b){
	if(b==1) return a%p;
	int s=ksm(a,b/2)%p;
	s=s*s%p;
	if(b%2==1) s=s*a%p;
	return s%p;
}
vector<int>s;
signed main(){
//	a=read(),b=read();
	//
	double a=545141919,b=998244353;
	printf("%.18lf\n",a/b);
	int x=546100679018817314%p,n=(1000000000000000000)%p;
	int ny=ksm(n,p-2)%p;
	int c=x*ny%p;
	cout<<c<<endl;
	for(int i=1;i*i<=c;i++) {
		if(c%i==0) {
			s.push_back(i);
			s.push_back(c/i);
		}
	}
	for(int i=0;i<s.size();i++){
		double xx=s[i];
		double yy=ksm(c/s[i],p-2)%p;
		cout<<(int)xx<<" "<<(int)yy<<endl;			
		cout<<(int)(xx*yy)%p<<endl;

		if(abs(xx/yy-a/b)<=1) {
//				printf("%.18lf\n",xx/yy);

		}
	}
	return 0;
}


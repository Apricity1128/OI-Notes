#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+100;
ll read(){
	int h=0;char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9'){
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
int main(){
	int n=25;
	int cnt=0;
	for(int i=1;i<=n;i++) {			cnt=0;

		for(int j=i+1;j<=n;j++) {
			for(int k=j+1;k<=n;k++) {
				int flag=1;
					for(int x=1;x<=1000;x++) {
					
					int s1=(x%i%j%k),s2=(x%i%k%j),s3=(x%j%i%k),s4=(x%j%k%i),s5=(x%k%i%j),s6=(x%k%j%i);
					
//					cout<<s1<<" "<<s2<<" "<<s3<<endl;
					if(s1==s2&&s2==s3&&s3==s4&&s4==s5&&s5==s6) {
						
					}else{
						flag=0;
						break;
					}
					}
					if(flag==1) {
//					cout<<i<<" "<<j<<" "<<k<<endl;
						cnt++;
					
					 } 
				}
//				cout<<cnt<<endl;
//				cout<<i%j%k<<" "<<i%(j%k)<<endl;
			
		}
		cout<<cnt<<endl;
	}
//	for(int i=k;i<=n;i++) {
		
//	}
	cout<<cnt;
	return 0;
}


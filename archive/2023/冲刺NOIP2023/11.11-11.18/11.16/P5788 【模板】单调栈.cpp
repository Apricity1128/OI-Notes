#include<bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int N=3e6+100;
int a[N],b[N];
stack<int>st;
int main() {
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
		while(!st.empty()) {
			int x=st.top();
			if(a[x]<a[i]) {
				b[x]=i;	
				st.pop();
			}else break;
		}
//		cout<<i<<endl;
		st.push(i); 
	} 
	for(int i=1;i<=n;i++) printf("%d ",b[i]);
	return 0;
}


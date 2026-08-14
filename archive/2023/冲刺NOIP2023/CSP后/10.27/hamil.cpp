#include <bits/stdc++.h>
#define ll long long
#define db if(dbg==1)
using namespace std;
const int dbg=0;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("hamil.in","r",stdin);
	freopen("hamil.out","w",stdout);
}
const int N=2505;
char w[N][N];
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<i;j++) {
			char x;
			scanf(" %c",&x);
			w[i][j]=w[j][i]=x;
		}
	}
	//
	for(int i=1;i<=n;i++) {
	db	if(i!=3) continue;
		list<int>lis;
		lis.push_back(i);
		auto k=lis.begin();
		db cout<<"?"<<(*k)<<endl;
		char c1=0,c2=0;
		for(int j=1;j<=n;j++) {
	db		cout<<j<<endl;
			if(j==i) continue;
			if(lis.size()==1) {
			db	cout<<"case1\n";
				lis.push_back(j);
			db	cout<<"**K"<<(*k);
			}else 
				if(w[*k][j]==c1) { //插后面 
			db		cout<<"case5.1\n";
					lis.insert(++k,j);
					if(k==lis.end()||w[*k][j]!=c1 ) k--;
				}else{ //插前面 
			db		cout<<"case5.2\n"; 
					lis.insert(k,j);
					k--;
					int pre= (*prev(k));
					if(k!=lis.begin()&&w[pre][j]!=c1) {
						k--;
					}
				}
			
			if(k==lis.begin()) k=prev(lis.end());
		c1=w[i][*next(lis.begin())];
		db	cout<<"K:"<<(*k)<<endl; 
		db	cout<<"PRINT";
	db	for(auto x:lis) cout<<x<<" ";
	db			cout<<endl;
		
		
//		cout<<(*(k))<<endl;
}
		printf("%d\n",n);
		for(auto j=lis.begin();j!=lis.end();j++) {
			printf("%d ",(*j));
		}
		printf("\n");
	} 
	return 0;
}


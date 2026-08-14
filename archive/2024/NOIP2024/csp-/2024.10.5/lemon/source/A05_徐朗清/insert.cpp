#include<iostream>
#include<algorithm>
#include<iomanip>
#include<cstring>
#include<cstdio>
#include<cmath>
#include<vector>
using namespace std;
const int N=5e6+5;
struct node {
	long long num,id;
} q[N];
int n,m,fl,top,head,cnt,a[N];
long long maxm[N],pre[N],mx,k;
long long ans;
int main() {
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1; i<=n; i++) scanf("%lld",&a[i]);
	if(m==1) {
		for(int i=1; i<=n; i++) ans+=a[i];
		ans+=k;
		printf("%lld",ans);
		return 0;
	}
	head=1,top=1;
	for(int i=1; i<=m-2; i++) {
		while(head-1<top&&q[top].num <a[i]) top--;
		q[++top]= {a[i],i};
	}
	for(int i=m-1; i<=n; i++) {
		cnt++;
		while(i-q[head].id>=m-1&&head-1<top) head++;
		while(q[top].num <a[i]&&head-1<top) top--;
		q[++top]= {a[i],i};
		if(i==m-1) {
			for(int i=1; i<m-1; i++) {
				maxm[cnt]=max(q[head].num,k);
				pre[cnt]=maxm[cnt]+pre[cnt-1];
				cnt++;
			}
		}
		maxm[cnt]=max(q[head].num,k);
//		cout<<i<<" "<<maxm[cnt]<<" ";
		pre[cnt]=maxm[cnt]+pre[cnt-1];
//		cout<<pre[cnt]<<endl;
	}
//	cout<<cnt<<endl;
	for(int i=1; i+m<=cnt; i++) {
		if(pre[i+m]-pre[i-1]>mx) {
//			cout<<pre[i+m-1]<<" "<<pre[i-1]<<endl;
			mx=pre[i+m]-pre[i-1];
			fl=i+m-1;
		}
	}
//	cout<<fl<<endl;
	head=1,top=0,ans=0;
	for(int i=n; i>=fl; i--) a[i+1]=a[i];
	a[fl]=k,n++;
//	for(int i=1; i<=n; i++) cout<<a[i]<<" ";
//	cout<<endl;
	for(int i=1; i<=m-1; i++) {
		while(head-1<top&&q[top].num <a[i]) top--;
		q[++top]= {a[i],i};
	}
	for(int i=m; i<=n; i++) {
		while(i-q[head].id>m-1&&head-1<top) head++;
		while(q[top].num <a[i]&&head-1<top) top--;
		q[++top]= {a[i],i};
//		cout<<i<<endl;
//		for(int j=head; j<=top; j++) {
//			cout<<j<<" "<<q[j].num <<" "<<q[j].id <<"\n";
//		}
//		cout<<endl;
		ans+=q[head].num ;
	}
	printf("%lld",ans);
	return 0;
}
/*
3 2 50
60 100 70
*/

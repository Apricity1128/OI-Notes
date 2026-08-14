#include<bits/stdc++.h>
using namespace std;
long long a[5000005],b[5000005],sum[5000005];
long long ans=0,maxx=0;
int n,m,A,flag;
int top=1,head=1;
pair<int,long long> st1[5000005],st2[5000005];
int main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	cin>>n>>m>>A;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m-2;i++){
		while(head-1<top&&st1[top].second<a[i]) top--;
		st1[++top]=make_pair(i,a[i]);
	}
	for(int i=m-1;i<=n;i++){
		while(i-st1[head].first>=0&&head-1<top) head++;
		while(st1[top].second<a[i]&&head-1<top) top--;
		st1[++top]=make_pair(i,a[i]);
		if(i==m-1){
			for(int i=1;i<=m-1;i++){
				
			}
		}
		b[i]=st1[top].second;
		sum[i-m+1]=sum[i-m]+b[i];
	}
	int len=n-m+1;
	for(int i=1;i<=len;i++){
		if(sum[i+m-1]-sum[i-1]>maxx){
			maxx=sum[i+m-1]-sum[i-1];
			flag=i+m-1;
		}
	}
	top=head=1;
	for(int i=1;i<=m-2;i++){
		while(head-1<top&&st2[top].second<a[i]) top--;
		if(i==flag) st2[++top]=make_pair(i+1,A);
		else st2[++top]=make_pair(i,a[i]);
	}
	for(int i=m-1;i<=n;i++){
		while(i-st2[head].first>=0&&head-1<top) head++;
		while(st2[top].second<a[i]&&head-1<top) top--;
		if(i>=flag) st2[++top]=make_pair(i,a[i]);
		else st2[++top]=make_pair(i+1,A);
		if(i==m-1){
			for(int i=1;i<=m-1;i++){
				
			}
		}
		ans+=st2[top].second;
	}
	cout<<ans;
	fclose(stdin);
	fclose(stdout);
	return 0;
}

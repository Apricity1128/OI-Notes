#include<iostream>
#include<cstdio>
#include<queue>
using namespace std;
#define int long long
int n,m,x,a[5000010],b[5000010],maxx[5000010],sum;
deque<int> q;
signed main(){
	freopen("insert.in","r",stdin);
	freopen("insert.out","w",stdout);
	cin>>n>>m>>x;
	for(int i=1;i<=n;i++){
		cin>>b[i];
	}
	int ans=0;
	for(int id=1;id<=n+1;id++){
		sum=0;
		for(int i=1;i<=n+1;i++){
			maxx[i]=0;
		}
		q.clear();
		for(int i=1;i<id;i++){
			a[i]=b[i];
		}
		a[id]=x;
		for(int i=id+1;i<=n+1;i++){
			a[i]=b[i-1];
		}
		for(int i=1;i<=n+1;i++){
			while(!q.empty()&&q.front()+m-1<=i-m+1) q.pop_front();
			while(!q.empty()&&a[q.back()]<a[i]) q.pop_back();
			q.push_back(i); maxx[i]=a[q.front()];
			if(i>=m){
				sum+=a[q.front()];
			}
		}
		ans=max(ans,sum);
	}
	cout<<ans;
	return 0;
}

#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
namespace RandomTreeGenerator{
	mt19937 rnd(time(0));
	const int N=1e5+500;
	int d[N],p[N];
    void generateRandomTree(int n){
    	printf("%d\n",n);
        for(int i=1;i<=n;++i) d[i]=1;
        for(int i=1;i<=n-2;++i) ++d[p[i]=rnd()%n+1];
        int now,pre;for(int i=1;i<=n;++i) if(d[i]==1){pre=now=i;break;}
        for(int i=1;i<=n-2;++i){
            int f=p[i];
			//Edge(now,f);
            printf("%d %d\n",now,f);
            if(--d[f]==1&&f<pre) now=f;
            else{while(d[++pre]!=1);now=pre;}
        }
        printf("%d %d\n",now,n);
//        Edge(now,n);
    }
}
int main(){
//	fil();
	return 0;
}


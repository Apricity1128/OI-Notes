#include<bits/stdc++.h>
using namespace std;

for (int i=1;i<=n;i++) {
    int a=read();
    int x=i-pre[a],y=n-i+1;
    if(x>y) swap(x,y);
    sum[1]++,sum[x+1]--,sum[y+1]--,sum[x+y+1]++;
    pre[a]=i;
}
for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
for(int i=1;i<=n;i++) sum[i]+=sum[i-1];
for(int i=1;i<=n;i++) printf("%d ",sum[i]);

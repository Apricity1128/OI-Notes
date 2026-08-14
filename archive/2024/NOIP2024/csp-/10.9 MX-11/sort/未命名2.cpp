
1
#include<bits/stdc++.h>
2
using namespace std;
3
#define 11 long long
4
5
6
}
7
void chkmax (11 &x, 11 T) { x=x>T?x:T;
const int N=315;
8
const 11 INF=1e18;
9
vector<int> G[N]; int n, a [N], sz [N];
10
int dis [N] [N], st[N], top;
11
12
13
14
}
15
16
17
18
19
20
void DFS (int u,int fa) {
sz [u]=(u<=n); st[++top]=u;
for (int v:G[u]) if (v!=fa) DFS (v. u),sz [u] +=sz [v];
11 dp [N] [N] [N];
int vis[N] [N];
#define pii pair<int, int>
queue<pii> Q;
void Sol() {
scanf("%d", &n); n++;
21
for (int i=1;i<= (n<<1); ++i) G[i].clear(); //
22
23
24
25
memset(dp[i][j]. 200, (n+1)* sizeof(11));
26
27
28
29
30
31
32
}
33
34
35
36
}
37
38
{
39
40
for (int i=1;i<= (n<<1); ++i) memset(vis[i],0, (n<<1|1) * sizeof(int)); for (int i=1;i<= (n<<1); ++i)
for (int j=1;j<= (n<<1); ++j) {
}
for (int i=2;i<=n; ++i) scanf("%d", a+i); for (int i=1,u,v; i<n; ++i) {
scanf("%d %d", &u,&v);
G[u].push_back(v) ;
G[v].push_back(u);
for (int i=1;i<=n; ++i) {
G[i].push_back(i+n);
G[i+n].push_back(i);
for (int u=1; u<= (n<<1); ++u) {
for (int v:G[u])
DFS (v.u);
for(;top: top--) dis [u] [st[top]]=sz [v]-sz [st[top]];
41
}
42
}
43
44
45
46
47
48
for (int u=1; u<=n; ++u)
for (int s:G[u])
for (int t:G[u]) if (s!=t) {
dp [s] [t][1]=0;
Q.push(make_pair(s, t));
vis[s][t]=1;
49
}
50
51
while (!Q.empty()) {
52
53
54
55
56
57
}
58
59
60
int s=Q.front().first, t=Q. front().second; Q.pop();
for (int i=1;i<=dis [s] [t]; ++i) chkmax (dp[s] [t] [i].dp[s] [t] [i-1]);
if (s<=n) for (int ss:G[s]) if (dis [ss] [t]>dis [s][t]) {
for (int i=1;i<=dis [s] [t]; ++i) chkmax (dp[ss] [t] [i+1],dp[s] [t] [i]+a[i+1]); if(!vis[ss] [t]) Q.push(make_pair(ss, t)), vis[ss] [t]=1;
if(t<=n) for (int tt:G[t]) if (dis[s] [tt]>dis [s] [t]) {
for (int i=1;i<=dis [s] [t]; ++i) chkmax (dp[s] [tt] [i+1], dp[s] [t] [i]+a[i+1]); if(!vis[s] [tt]) Q.push(make_pair(s. tt)),vis [s] [tt]=1;
61
}
62
}
63
64
65
66
67
11 ans=0;
for (int s=n+1; s<= (n<<1); ++s)
for (int t=n+1; t<= (n<<1); ++t)
chkmax (ans, dp[s] [t] [n]);
printf("%lld\n", ans);
68
}
69
int main() {
70
71
72
73
// freopen ("a.in","r", stdin);
// freopen ("a.out", "w", stdout);
int test_case; scanf("%d", &test_case);
while(test_case--) {
74
Sol();
75
}
76
return 0;
77
}

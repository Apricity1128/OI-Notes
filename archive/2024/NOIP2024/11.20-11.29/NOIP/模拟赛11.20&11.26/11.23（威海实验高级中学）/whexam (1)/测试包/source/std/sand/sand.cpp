#include<bits/stdc++.h>
#define IXcape cout<<endl;return 0
#define Venti cout<<"\nVenti!\n"
using namespace std;
const int V=2e2+10,E=30;
bool del[V][V][V],vis[V][V];
int n,m,k;
vector<int> g[V];
struct node{
    int id,t,cnt;
};

inline
void bfs(void){
	queue<node>q;
    q.push(node{1,0,0});
    vis[1][0]=1;
    bool flag=0;
    while(q.size()){
        node x=q.front();
		q.pop();
        if(x.id==n){
            cout<<x.t<<'\n';
            flag=1;
            break;
        }
        int t=x.t;
        for(int i=0;i<g[x.id].size();i++){
            int y=g[x.id][i];
            if(del[(k?(t%k+1):t+1)][x.id][y]==0){
                if(vis[y][(k?(t%k+1):t+1)]==0){
                    q.push(node{y,t+1,0});
                    vis[y][(k?(t%k+1):t+1)]=1;
                }
            }
        }
        if(vis[x.id][(k?(t%k+1):t+1)]==0){
            q.push(node{x.id,t+1,x.cnt+1});
            vis[x.id][(k?(t%k+1):t+1)]=1;
        }
    }
    if(!flag)
    	cout<<"No solution.";
}

signed main(){
    freopen("sand.in","r",stdin);
    freopen("sand.out","w",stdout);
    ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int x,y;
        cin>>x>>y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    
    cin>>k;
    for(int i=1;i<=k;i++){
        int x,y;
        while(cin>>x>>y){
            if(x==0&&y==0) 
				break;
            del[i][x][y]=del[i][y][x]=1;
        }
    }
    bfs();
    IXcape;
}

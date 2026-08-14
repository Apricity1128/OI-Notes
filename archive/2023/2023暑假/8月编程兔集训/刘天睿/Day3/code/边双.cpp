int fa[MAXN],sm[MAXN],vis[MAXN],in[MAXN];
//sm表示差分后子树和,in表示是否是u到根路径上的点 
int find(int x);
void merge(int x,int y); 
void dfs(int u,int fa)
{
	vis[u]=1;in[u]=1;
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(v==fa)
			continue;
		if(in[v])
		{
			sm[u]++;
			sm[v]--;
		}
		if(!vis[v])
		{
			dfs(v,u);
			sm[u]+=sm[v];
			if(sm[v])
				merge(u,v);
		}
	}
	in[u]=0;
}

int dfn[MAXN],low[MAXN],in[MAXN],st[MAXN],top,cnt,sum;
vector<int> scc[MAXN];
void tarjin(int u)
{
	dfn[u]=low[u]=++cnt;
	in[u]=1;st[++top]=u;
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(!dfn[v])
		{
			tarjin(v);
			low[u]=min(low[u],low[v]);
		}
		else if(in[v])
			low[u]=min(low[u],dfn[v]);
	}
	if(dfn[u]==low[u])
	{
		int x;sum++;
		do
		{
			x=st[top--];in[x]=0;
			scc[sum].push_back(x);
		}while(x!=u);
	}
}



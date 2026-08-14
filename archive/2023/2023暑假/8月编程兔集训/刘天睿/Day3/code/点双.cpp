int fa[MAXN],sm[MAXN],vis[MAXN],st[MAXN],id[MAXN],in[MAXN],F[MAXN],top;
//sm表示差分后子树和 ,vis表示是否访问过，st存u到根路径上的点，id[u]表示u所在st的编号,in表示是否是u到根路径的点，F表示父亲 
int find(int x);
void merge(int x,int y);
void dfs(int u,int fa)
{
	vis[u]=1;F[u]=fa;
	st[++top]=u;id[u]=top;in[u]=1;
	for(int i=head[u];i;i=e[i].ne)
	{
		int v=e[i].v;
		if(v==fa) continue;
		if(in[v])
		{
			sm[u]++;
			sm[st[id[v]+1]]--;
		}
		if(!vis[v])
		{
			dfs(v,u);
			sm[u]+=sm[v];
			if(sm[v])
				merge(u,v);
		}
	}
	top--;in[u]=0;
}
vector<int> BCC[MAXN];
int BCC_tot,BCC_id[MAXN];
void solve()
{
	for(int i=1;i<=n;++i)
		fa[i]=i;
	for(int i=1;i<=n;++i)
		if(!vis[i])
			dfs(i,0);
	for(int i=1;i<=n;++i)
		if(F[i]&&find(i)==i)
			BCC_id[i]=++BCC_tot;
		else if(!F[i]&&!head[i])
		//特判一个点一个连通块的情况
		{
			BCC_id[i]=++BCC_tot; 
			BCC[BCC_tot].push_back(i);
		}
	for(int i=1;i<=n;++i)
		if(F[i])
		{
			BCC[BCC_id[find(i)]].push_back(i);
			BCC[BCC_id[find(i)]].push_back(F[i]);
		}
	//去重
	for(int i=1;i<=n;++i)
		vis[i]=0; 
	for(int i=1;i<=BCC_tot;++i)
	{
		vector<int> res;
		for(auto j:BCC[i])
			if(!vis[j])
				vis[j]=1,res.push_back(j);
		BCC[i]=res;
		for(auto j:BCC[i])
			vis[j]=0;
	}
}

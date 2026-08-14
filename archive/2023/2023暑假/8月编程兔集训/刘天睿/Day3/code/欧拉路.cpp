int st[MAXN],top;
void dfs(int u)
{
	for(int &i=head[u];i;i=e[i].ne)
		dfs(e[i].v);
	st[++top]=u;
}



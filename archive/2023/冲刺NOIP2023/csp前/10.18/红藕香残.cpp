void dfs(int l,int r,int R,int k,vector<int>v) {
	if(k==0) {
		int ll=l,sum=0;
		for(int i=v.size()-1;i>=0;i--) {
			int y=v[i];	
			sum=gcd(sum,query(ll,y-1));
			ll=y+1;	
		}
		sum=gcd(sum,query(ll,R));
		ans=max(ans,sum);
		return ;
	}
	vector<int>t=v;
	for(int i=s[r].size()-1;i>=0;i--) {
		int y=s[r][i].l;
		if(y<l) return ;
		t.push_back(y);
		dfs(l,y-1,R,k-1,t);
		t.pop_back();
	}
}

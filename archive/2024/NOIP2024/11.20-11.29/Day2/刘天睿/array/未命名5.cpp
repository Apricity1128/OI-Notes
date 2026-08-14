for(int i=1;i<=n;i++)//枚举物品种类 
{
	cin>>c[i]>>w[i]>>num[i];//c,w,num分别对应 体积,价值,个数 
	if(V/c[i] <num[i]) num[i]=V/c[i];//求lim
	for(int mo=0;mo<c[i];mo++)//枚举余数 
	{
		head=tail=0;//队列初始化 
		for(int k=0;k<=(V-mo)/c[i];k++) 
		{
			int x=k;
			int y=f[k*c[i]+mo]-k*w[i];
			while(head<tail && que[head].pos<k-num)head++;//限制长度
			while(head<tail && que[tail-1].value<=y)tail--;
			que[tail].value=y,que[tail].pos=x;
			tail++;
			f[k*c[i]+mo]=que[head].value+k*w[i];
		}
	}
}

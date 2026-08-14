#include<bits/stdc++.h>
using namespace std;

const int INF = 0x3f3f3f3f;
const int MAXN = 205;
const int dx[] = {0,0,0,-1,1};
const int dy[] = {0,-1,1,0,0};

int n,m,ans,sx,sy,k;
char mp[MAXN][MAXN];
int f[MAXN][MAXN];

struct Period{
	int bgn,end,dir; //每个时段的开始、结束时间及船的方向 
} p[MAXN];		// 记录各时间区间及方向的信息

struct Node{
	int pos,val;
};

deque<Node> q;

void caculate(int x,int y,int dir,int len){//起点、方向、时长窗口区间
	q.clear();
	int idx = 0;
    // idx : 相对于本区间开始位置的、本方向上的位移量
	while(x >= 1 && x <= m && y >= 1 && y <= n){
		if(mp[y][x] == 'x'){ //注意此处和下面的行号列号
		    q.clear();
		}else{
			while(!q.empty() && q.back().val <= f[y][x] - idx)
			    q.pop_back(); // 递减的单调队列
			q.push_back((Node){idx,f[y][x] - idx});
            		// j、pos 都是相对于起始位置的相对位置，一减即得到区间长度
			if(idx - q.front().pos > len) 
			    q.pop_front();// 把队首往后调整至落入当前时长的“窗口区间”内
			f[y][x] = q.front().val + idx;
			ans = max(ans,f[y][x]);
		}
		x += dx[dir];
		y += dy[dir];
		idx++; //改变当前的位置和距离
	}
}

int main(){
	scanf("%d%d%d%d%d",&n,&m,&sx,&sy,&k);
	for(int i = 1;i <= n;i++){
		for(int j = 1;j <= m;j++){
		    cin >> mp[i][j];
		    f[i][j] = -10000;
		}
	}
	for(int i = 1;i <= k;i++)
	    scanf("%d%d%d",&p[i].bgn,&p[i].end,&p[i].dir);
	f[sx][sy] = 0;
	for(int i = 1;i <= k;i++){// 按时段来推
		int len = p[i].end - p[i].bgn + 1;// 当前时间区间的时长
		switch(p[i].dir){		  // 4 个方向
			case 1:
				for(int j = 1;j <= m;j++)
				    caculate(j,n,1,len); //上
				break;
			case 2:
				for(int j = 1;j <= m;j++)
				    caculate(j,1,2,len); //下
				break;
			case 3:
				for(int j = 1;j <= n;j++)
				    caculate(m,j,3,len); //左
				break;
			case 4:
				for(int j = 1;j <= n;j++)
				    caculate(1,j,4,len); //右
				break;
		}
	}
	printf("%d\n",ans);
	return 0;
}

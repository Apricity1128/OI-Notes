#include "testlib.h"
#include<iostream>
#include <vector>
using namespace std;

int readAns(InStream& stream,int N,int M,int A,int B,int X)
{
	int n=stream.readInt();
	if(n==-1) return -1;
	if(n<0||n>N*M/3) stream.quitf(_wa,"case %d:number of L is not in legal range",X);
	vector<vector<bool> > vis(N,vector<bool>(M,0));
	vis[A-1][B-1]=2;
	for(int i=0;i<n;++i)
	{
		int x=stream.readInt(1,N,"x-position of L")-1;
		int y=stream.readInt(1,M,"y-position of L")-1;
		int h=stream.readInt();
		int w=stream.readInt();
		if(h==0||w==0) stream.quitf(_wa,"case %d:%d-th L's H or W can't be 0",X,i+1);
		if(x+h<0||x+h>N-1) stream.quitf(_wa,"case %d:%d-th L's X-direction is out of limit",X,i+1);
		if(y+w<0||y+w>M-1) stream.quitf(_wa,"case %d:%d-th L's Y-direction is out of limit",X,i+1);
		for(int j=0;j<=h;++j)
		{
			if(vis[x+j][y]==2) stream.quitf(_wa,"case %d:%d-th L covers the obstacle point",X,i+1);
			if(vis[x+j][y]==1) stream.quitf(_wa,"case %d:point (%d,%d) is covered twice",X,x+j,y);
		}
		for(int j=0;j>=h;--j)
		{
			if(vis[x+j][y]==2) stream.quitf(_wa,"case %d:%d-th L covers the obstacle point",X,i+1);
			if(vis[x+j][y]==1) stream.quitf(_wa,"case %d:point (%d,%d) is covered twice",X,x+j,y);
		}
		for(int j=0;j<=w;++j)
		{
			if(vis[x][y+j]==2) stream.quitf(_wa,"case %d:%d-th L covers the obstacle point",X,i+1);
			if(vis[x][y+j]==1) stream.quitf(_wa,"case %d:point (%d,%d) is covered twice",X,x,y+j);
		}
		for(int j=0;j>=w;--j)
		{
			if(vis[x][y+j]==2) stream.quitf(_wa,"case %d:%d-th L covers the obstacle point",X,i+1);
			if(vis[x][y+j]==1) stream.quitf(_wa,"case %d:point (%d,%d) is covered twice",X,x,y+j);
		}
		for(int j=0;j<=h;++j) vis[x+j][y]=1;
		for(int j=0;j>=h;--j) vis[x+j][y]=1;
		for(int j=0;j<=w;++j) vis[x][y+j]=1;
		for(int j=0;j>=w;--j) vis[x][y+j]=1;
	}
	for(int i=0;i<N;++i)
		for(int j=0;j<M;++j)
			if(vis[i][j]==0)
				stream.quitf(_wa,"case %d:point (%d,%d) is not covered",X,i,j);
	return 1;
}

int main(int argc, char* argv[])
{
	registerTestlibCmd(argc,argv);
	int T=inf.readInt(1,1000000,"T");
	for(int I=1;I<=T;++I)
	{
		int n=inf.readInt(1,1000000,"n");
		int m=inf.readInt(1,1000000,"m");
		int a=inf.readInt(1,n,"a");
		int b=inf.readInt(1,m,"b");
		int res=readAns(ouf,n,m,a,b,I);
	}
	quitf(_ok, "ok good job!");
}

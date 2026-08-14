#include <bits/stdc++.h>
#include "number.h"
using namespace std;
BigInt zero_dingdongjidagoujiaodaixingfenji;
BigInt operator &(BigInt x,BigInt y)
{
	for(int i=0;i<=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;++i)
	x.a[i]&=y.a[i];
	return x;
}
BigInt operator |(BigInt x,BigInt y)
{
	for(int i=0;i<=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;++i)
	x.a[i]|=y.a[i];
	return x;
}
BigInt operator ^(BigInt x,BigInt y)
{
	for(int i=0;i<=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;++i)
	x.a[i]^=y.a[i];
	return x;
}
BigInt operator <<(BigInt x,int k)
{
	for(int i=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;i>=k;--i)
	x.a[i]=x.a[i-k];
	for(int i=0;i<k;++i)
	x.a[i]=0;
	return x;
}
BigInt operator >>(BigInt x,int k)
{
	for(int i=0;i<=MAXN_guanzhujiaran_dundunchifengkuangxingqisi-k;++i)
	x.a[i]=x.a[i+k];
	for(int i=MAXN_guanzhujiaran_dundunchifengkuangxingqisi-k+1;i<=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;++i)
	x.a[i]=0;
	return x;
}
BigInt operator +(BigInt x,BigInt y)
{
	BigInt z=zero_dingdongjidagoujiaodaixingfenji;
	bool jw=0;
	for(int i=0;i<=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;++i)
	z.a[i]=jw^x.a[i]^y.a[i],jw=(x.a[i]&y.a[i])|(x.a[i]&jw)|(jw&y.a[i]);
	return z;
}
bool operator >(BigInt x,BigInt y)
{
	for(int i=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;i>=0;--i)
	{
		if(x.a[i]>y.a[i])
		return 1;
		if(x.a[i]<y.a[i])
		return 0;
	}
	return 0;
}
bool operator <(BigInt x,BigInt y)
{
	for(int i=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;i>=0;--i)
	{
		if(x.a[i]<y.a[i])
		return 1;
		if(x.a[i]>y.a[i])
		return 0;
	}
	return 0;
}
bool operator >=(BigInt x,BigInt y)
{
	for(int i=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;i>=0;--i)
	{
		if(x.a[i]>y.a[i])
		return 1;
		if(x.a[i]<y.a[i])
		return 0;
	}
	return 1;
}
bool operator <=(BigInt x,BigInt y)
{
	for(int i=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;i>=0;--i)
	{
		if(x.a[i]<y.a[i])
		return 1;
		if(x.a[i]>y.a[i])
		return 0;
	}
	return 1;
}
bool operator ==(BigInt x,BigInt y)
{
	for(int i=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;i>=0;--i)
	{
		if(x.a[i]==y.a[i])
		continue;
		return 0;
	}
	return 1;
}



namespace grader{
	inline int read()
	{
		int s=0,f=1;
		char c=getchar();
		while(c<'0'||c>'9')
		{
			if(c=='-')
			f=-1;
			c=getchar(); 
		}
		while(c>='0'&&c<='9')
		{
			s=s*10+c-'0';
			c=getchar();
		}
		return s*f;
	}
	char s[2011];
	int n,m,A;
	BigInt a[2007],ans;
	int cnt;
	bool Query(int x,BigInt y)
	{
		++cnt;
		return a[x]>y;
	}
	inline void Run()
	{
		n=read(),m=read(),A=read();
		for(int i=1;i<=n;++i)
		{
			scanf("%s",s);
			for(int i=0;i<m;++i)
			{
				if(i<m-1-i)
				swap(s[i],s[m-1-i]);
				else
				break;
			}
			for(int i=m;i<=2009;++i)
			s[i]='0';
			a[i]=Init_BigInt(s);
			ans=max(ans,a[i]);
		}
		if(Solve(n,m)==ans)
		{
			if(cnt<=A)
			printf("Accept! cnt=%d",cnt);
		}
		else
		{
			printf("Wrong Answer!");
		}
	}
}

BigInt Solve(int n,int m);
bool Query(int x,BigInt y)
{
	return grader::Query(x,y);
}

BigInt Init_BigInt(char *s)
{
	BigInt f;
	for(int i=0;i<=MAXN_guanzhujiaran_dundunchifengkuangxingqisi;++i)
	f.a[i]=s[i]-'0';
	return f;
}
int main()
{
	grader::Run();
	return 0;
}
//g++ ‐o number.exe number.cpp grader.cpp ‐O2 ‐std=c++14 ‐lm

# 数位DP

2023.4.3

### 一些前话

​	今天是省选结束后的第一天，偌大的机房里只剩我们新高一的同学们了，qyc的键盘旁边还放着可爱的克克莉丝小姐，呜呜，好想qyc呀。她好像还在机房，却好像不在，她可能跟王娟出去玩了吧，我明年会不会也像这样呢？	

​	赵老师和万老师一直在讨论省选的成绩，自己在平邑还感冒了一直在咳嗽...这两天好像梦一般呀，oi也是梦一样的呢，见到了好久未见的老朋友，是朋友吗？是吧，可以是，也可以不是。

​	赵老师一直在小声嘀咕着什么，我也大概清楚他在嘀咕什么。仔细想想，一个月前，我在哪里？

> ​	心情很沉重，一边咳嗽一边敲击着键盘，想吗，很想呀。
>

> ​	[省选游记贴，防丢](https://www.luogu.com.cn/discuss/592168)
>

### 和正文有关的前话

> ​	记得大概是三年以前在Coduck学的数位dp吧，做出了Luogu上的第一道蓝题Windy数还沾沾自喜，实际上自己啥也不会，用赵老师的话说就是没有把原理搞明白，死记硬背！好像确实，那么现在就只好补上了。
>

## 模型1

​	对了必须得补充一下，做的每一道题必须得整理模型，数位dp的模型很套路属于一眼题，但像其他的dp和图论网络流的建模会比较复杂，不然为什么会有数学建模比赛呢？

​	给定一个闭区间 $[l,r]$, 其中 $l,r$ 都是 $1e18$ 或者 $2^{31}$ 这样的数量级的，求区间内满足某个条件数的个数，那么这个条件可以是如下经典模型：

1. 某一位数是 $x$ ，

2. 连续的若干位数是 $abc$ ;

3. 相邻的两个数之间存在某种关系  （包括 +  - * / > <)

   特殊的，例如求一个不降数。

4. 这个数整体满足一定特性 ，例如各位数字之和的特性。

​	显然，这些条件和数的大小无关，而和 **数的组成** 有关。

### 例题1.  不含4的数

#### 思想

- 先用前缀和的思想将 $[l,r]$ 替换为 $[0,r] - [0,l-1] $，比较简单不多讲

- 枚举数的每一位可以取多少，对于这一题来说不能取4
- 注意到枚举的时候有一个**上限**，并非每一位都能取[0,9], ，上界和那个数本身有关系，需要一个lim来判断是否有上界
- 对于取[0,9]这些数来说有一个“通法”，这些数采用记忆化搜索，有上界的数直接暴力就行

#### 要点

- **注意开 long long** 包括函数的传参什么的，不放心乘上 $1ll$ 转换
- 由于是计数类问题，边界为在len=0下返回1
- 记忆化数组 $f$ 和 把每一位拆出来的数组 $a$ 的初始化
- 记忆化别忘了就行

#### Code

```` cpp
const int N=22; //数位 
int a[N];
ll f[N];
ll dfs(int len,bool lim){
	if(len==0) return 1;//求个数 
	if(f[len]!=-1&&!lim) return f[len];
	int up=lim?a[len]:9;
	ll ans=0;
	for(int i=0;i<=up;i++) {
		if(i==4) continue;
		ans+=dfs(len-1,lim&&i==up);
	}
	if(!lim) f[len]=ans;
	return ans;
}
ll solve(ll x){
	int cnt=0;
	memset(a,0,sizeof a);
	memset(f,-1,sizeof f);
	while(x) {
		a[++cnt]=x%10;
		x/=10;
	}
	return dfs(cnt,1);
}
````

### 2.含49的数

- 正难则反，这点很关键。
- 你会发现**求含49的数这件事是很困难的，所以转换为怎么求不含49的数**
- 在参数里额外建一个 $pre$ 就行
- 对于一个数a=1234。其第一位是4，第2位是3，第3位是2，第4位是1；
- 我们虽然是从第4位开始往第1位上填。实际上仍然是正序 。所以判断 $pre==4$ , $i==9$ 就行

#### Code

``` cpp
ll dfs(int len,int lim,int pre) {
	/*
		对于一个数a=1234
		其第一位是4，第2位是3，第3位是2，第4位是1
		我们虽然是从第4位开始往第1位上填。
		实际上仍然是正序 
	*/ 
	if(len==0) return 1;
	if(f[len][pre]!=-1&&!lim) return f[len][pre];
	int up=lim?a[len]:9;
	ll ans=0;
	for(int i=0;i<=up;i++){
		if(i==9&&pre==4) 
		ans+=dfs(len-1,lim&&i==up,i);
	}
	if(!lim) f[len][pre]=ans;

```

### 3.不要62

曾经的难题，现在来看已经很简单了

```cpp
ll dfs(int len,bool lim,int pre) {
	if(len==0) return 1;
	if(f[len][pre]!=-1&&!lim) return f[len][pre];
	int up=lim?a[len]:9;
	ll ans=0;
	for(int i=0;i<=up;i++){
		if(i==4||(i==2&&pre==6)) continue;
		ans+=dfs(len-1,lim&&i==up,i);
	}
	if(!lim) f[len][pre]=ans;
	return ans; 
}
```

### 4.不下降数

只需要判断相邻两个数大小关系就可以了。

```cpp
for(int i=0;i<=up;i++){
	if(i<pre) continue;
	ans+=dfs(len-1,lim&&i==up,i);
}
```

### 5. Windy数

求相邻两位之差>=2的数的个数。

不含前导0

- 前导0需要新开一个参数记录是否前面全是0
- 前导0这个东西显然也需要记忆化

```cpp
ll dfs(int len,bool lim,int pre,bool qd0){
	if(len==0) return 1;
	if(!lim&&f[len][pre][qd0]!=-1) return f[len][pre][qd0];
	int up=lim?a[len]:9;
	ll ans=0;
	for(int i=0;i<=up;i++){
		if(abs(pre-i)>=2||qd0) {
			ans+=dfs(len-1,lim&&i==up,i,qd0&&(i==0));
		}
	}
	if(!lim) f[len][pre][qd0]=ans;
	return ans;
}
```

Q：为什么会用到前导0？

A：比如说4位数0158，实际上仍然是windy数，如果不特判前导0的话在0和1之间就挂了

### 6.QQ靓号

1. 2或4的个数都不能超过1
2. 2和4不能紧挨着

```` C++
ll dfs(int len,int pre,bool lim,int num2,int num4){
	if(num2>=2||num4>=2) return 0;
	if(f[len][pre][num2][num4]!=-1&&!lim){
		return f[len][pre][num2][num4];
	}
	if(len==0) return 1;
	int up=lim?a[len]:9;
	ll ans=0;
	for(int i=0;i<=up;i++) {
		if(i==4&&pre==2) continue;
		if(i==2&&pre==4) continue;
		ans+=dfs(len-1,i,lim&&i==up,num2+(i==2),num4+(i==4));
	}
	if(!lim) f[len][pre][num2][num4]=ans;
	return ans;
}
````

> `if(f[len][pre][num2][num4]!=-1&&!lim)中的!=打成了==了,调了五分钟,引以为戒.`

## 模型2

​	第二类模型，更多的是统计一些数字在所有数中出现了几次

### 1.数字计数

​	统计a~b中1到9各出现多少次

​	对于1到9分别求即可

- 我们需要什么？
- 首先前导0肯定不能算0
- 在dfs的参数中需要有一个参数sum来保存当前已经出现多少个数字了，这样在len=0走到终点的时候才能返回
- 注意sum也必须在记忆化中，因为不同的sum代表不同的选择，对结果有不同的影响

### Code

``` cpp
#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=15;
ll f[N][N],a[N];
int dig;
ll dfs(int len,bool lim,bool qd0,ll sum){
	if(len==0) return sum;
	if(!lim&&((f[len][sum]!=-1)&&!qd0)) return f[len][sum];
	int up=lim?a[len]:9;
	ll ans=0;
	for(int i=0;i<=up;i++){
		ans+=dfs(len-1,lim&&(i==up),qd0&&i==0,sum+((i==dig)&&(i!=0||qd0==0||dig!=0)));
	}
	if(!lim&&!qd0) f[len][sum]=ans;
	return ans;
}
ll calc(ll x){
	memset(f,-1,sizeof f);
	memset(a,0,sizeof a);
	int cnt=0;
	while(x){
		a[++cnt]=x%10;
		x/=10;
	}	
	return dfs(cnt,1,1,0);
}
int main(){
	ll a,b;
	cin>>a>>b;
	for(dig=0;dig<=9;dig++){
		cout<<calc(b)-calc(a-1)<<" ";
	}
	return 0;
}
```



​	
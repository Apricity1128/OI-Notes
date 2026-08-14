{{ self.title() }}

{{ s('description') }}

你有一棵 $n$ 个点的树，和一个数字 $k$。你要对一个点 $u$ 解决如下问题：

首先把 $u$ 点当成根，并且把每条边定向成从根指向子孙的有向边。
你可以添加额外 $k$ 条有向边。
你希望从根到其他所有点的最大距离最小，这里我们认为每条有向边的距离为 1。
你需要对于$u=1\cdots n$，这 $n$ 个点，都输出对应的距离。

{{ s('input format') }}

{{ self.input_file() }}

第一行输入两个整数 $n$ 和 $k$。

接下来 $n-1$ 行，每行两个整数 $u$ 和 $v$  表示一条树边。

{{ s('output format') }}

{{ self.output_file() }}

一行包含 $n$ 个整数，其中第 $i$ 个的整数，表示 $u=i$ 表示对应的答案。

{{ s('sample', 1) }}

{{ self.sample_text() }}

{{ s('sample', 2 )}}

{{ self.sample_file() }}

{{ s('subtasks') }}

对于所有的数据，保证 $2 \leq n \leq 3 \times 10^5$, $1 \leq k \leq n - 1$, $n \cdot k \leq 3 \times 10^5$。

一共 6 个子任务：

子任务 1 (15分): $n \leq 10$。

子任务 2 (35分): $n \leq 1000$。

子任务 3 (15分): $n \leq 5000$。

子任务 4 (15分): $k \leq 10$。

子任务 5 (10分): $n \cdot k \leq 5 \times 10^4$。

子任务 6 (10分): 无特殊限制。


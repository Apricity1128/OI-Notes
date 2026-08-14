{{ self.title() }}

{{ s('description') }}

有 $n$ 个数 $a_1, a_2, \ldots, a_n$，你可以把它们分成若干组，使得每组有一个或者两个数，每组的权值为组内所有数的异或和。

问，所有组的权值的最大值最小是多少？

{{ s('input format') }}

{{ self.input_file() }}

第一行一个整数 $n$。

接下来一行 $n$ 个整数 $a_1, a_2, \ldots, a_n$。

{{ s('output format') }}

{{ self.output_file() }}

一个整数表示答案。

{{ s('sample', 1) }}

{{ self.sample_text() }}

{{ s('sample', 2) }}

{{ self.sample_text() }}

{{ s('sample', 3) }}

{{ self.sample_file() }}

{{ s('subtasks') }}

对于所有的数据，保证 $n \leq 5 \times 10^5$，$0 \leq a_i < 2^{30}$。

一共 5 个子任务：

子任务 1 (20分): $n \leq 10$。

子任务 2 (10分): $a_i \leq 3$。

子任务 3 (20分): $n \leq 500$。

子任务 4 (30分): $n \leq 30000$。

子任务 5 (20分): 无特殊限制。


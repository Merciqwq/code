编译：将交互器`main.cpp`和选手文件一起编译。

```bash
g++ -O2 --std=c++11 -o main main.cpp solution.cpp
```

交互器一次执行一个测试点，样例数据在`../samples`下。

交互器接收三个参数 `test_data` `baseline_objective` `score_output`，分别表示测试文件、基线结果、选手根据基线结果换算得到的此测试点的分数。例如（请将测试输入、基线目标文件换为你的环境下的真实路径）：

```bash
./main ../samples/sample_01.in ../samples/baseline_sample_01.in ./score.txt
```

你只需要提交 `solution.cpp`。
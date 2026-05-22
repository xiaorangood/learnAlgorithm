# 第0章 安装环境

## 步骤1：Vscode

- [visual studio code ](https://code.visualstudio.com/)
- 插件：
  - C/C++ Extension Pack
  - Chinese (Simplified) (简体中文) Language Pack for Visual Studio Code
  - GitLens — Git supercharged



## 步骤2：Mingw+clang

- 清华大学开源软件镜像站MSYS2 软件仓库：https://mirrors.tuna.tsinghua.edu.cn/help/msys2/

- 下载安装msys2：https://mirrors.tuna.tsinghua.edu.cn/msys2/distrib/x86_64/
  - 找到名为 msys2-<架构>-<日期>.exe 的文件（如 msys2-x86_64-20141113.exe），下载安装即可。
- 打开MSYS2 UCRT64窗口（msys2有多个环境，用UCRT64环境，黄色图标），mysys2换源：
  - `sed -i "s#https\?://mirror.msys2.org/#https://mirrors.tuna.tsinghua.edu.cn/msys2/#g" /etc/pacman.d/mirrorlist*`
- 安装gcc和clang：
  - pacman -S mingw-w64-ucrt-x86_64-gcc
  - pacman -S mingw-w64-ucrt-x86_64-clang-tools-extra
  - pacman -S mingw-w64-ucrt-x86_64-gdb
- 设置环境变量：`此电脑`右击，`属性`，`高级属性`，`环境变量`，`系统变量`，Patch。
  - 添加：C:\msys64\ucrt64\bin



## 步骤3：验证命令

打开cmd命令行，依次输入以下命令验证：

```shell
gcc --version
g++ --version
clang++ --version
gdb --version
```

执行命令输出。

```shell
C:\Users\xxx>gcc --version
gcc (Rev13, Built by MSYS2 project) 15.2.0
Copyright (C) 2025 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

C:\Users\xxx>g++ --version
g++ (Rev13, Built by MSYS2 project) 15.2.0
Copyright (C) 2025 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

C:\Users\xxx>clang++ --version
clang version 21.1.8
Target: x86_64-w64-windows-gnu
Thread model: posix
InstalledDir: C:/msys64/ucrt64/bin

C:\Users\rgan>gdb --version
GNU gdb (GDB) 17.1
Copyright (C) 2025 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
```



## 步骤4：创建文件

创建[helloC.c](00_createEnv\helloC.c)文件：

```c
#include <stdio.h>
int main() {
  printf("Hello, World!\n");
  return 0;
}
```

创建[helloCpp.cpp](00_createEnv\helloCpp.cpp)文件：

```c++
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    vector<string> msg{"Hello", "C++", "World", "from", "VS Code", "and the C++ extension!"};

    for (const string &word : msg)
    {
        cout << word << " ";
    }
    cout << endl;
}

```



## 步骤5：配置Task，编译运行

### （1）C语言环境

选择当前文件为`helloC.c`，执行操作：

- 点击菜单栏中`终端`，`配置默认生成任务`
- 选择`C/C++: gcc.exe 生成活动文件`选项，其编译器路径为：`C:\msys64\ucrt64\bin\gcc.exe`
- 跳转到`.vscode\tasks.json`文件，"tasks"列表下自动增加一个字段元素。

切换回`helloC.c`文件，执行操作验证配置：

- 点击菜单栏中`终端`，`运行生成任务`
- Vscode下方的终端中显示：
  - 正在执行任务: C/C++: gcc.exe 生成活动文件
  - 正在启动生成...
  - cmd /c chcp 65001>nul && C:\msys64\ucrt64\bin\gcc.exe -fdiagnostics-color=always -g C:\helloAlg\00_createEnv\helloC.c -o C:\helloAlg\00_createEnv\helloC.exe
  - 生成已成功完成。
- 文件同级目录会显示`helloC.exe`文件

### （2）C++语言环境

选择当前文件为`helloCpp.cpp`，执行操作：

- 菜单栏中`终端`，`配置默认生成任务`，
- 选择`C/C++: g++.exe 生成活动文件`选项，其编译器路径为：`C:\msys64\ucrt64\bin\g++.exe`
- 跳转到`.vscode\tasks.json`文件，"tasks"列表下再次自动增加一个字段元素。
- "args"列表下，增加元素："-std=c++20",

切换回`helloCpp.cpp`文件，执行操作验证配置：

- 点击菜单栏中`终端`，`运行生成任务`
- Vscode下方的终端中显示：
  - 正在执行任务: C/C++: g++.exe 生成活动文件
  - 正在启动生成...
  - cmd /c chcp 65001>nul && C:\msys64\ucrt64\bin\g++.exe -std=c++20 -fdiagnostics-color=always -g C:\helloAlg\00_createEnv\helloCpp.cpp -o C:\helloAlg\00_createEnv\helloCpp.exe
  - 生成已成功完成。
- 文件同级目录会显示`helloCpp.exe`文件

### （3）最后的task.json文件

最终的task.json文件：[.vscode\tasks.json](./.vscode\tasks.json)

官方创建task.json文件的演示：https://www.bilibili.com/video/BV1dW4y1J7st/

官方对task.json的一些解释：https://code.visualstudio.com/docs/cpp/config-mingw#_understanding-tasksjson

```json
{
	"version": "2.0.0",
	"tasks": [
		{
			"type": "cppbuild",
			"label": "C/C++: gcc.exe 生成活动文件",
			"command": "C:\\msys64\\ucrt64\\bin\\gcc.exe",
			"args": [
				"-fdiagnostics-color=always",
				"-g",
				"${file}",
				"-o",
				"${fileDirname}\\${fileBasenameNoExtension}.exe"
			],
			"options": {
				"cwd": "${fileDirname}"
			},
			"problemMatcher": [
				"$gcc"
			],
			"group": "build",
			"detail": "编译器: C:\\msys64\\ucrt64\\bin\\gcc.exe"
		},
		{
			"type": "cppbuild",
			"label": "C/C++: g++.exe 生成活动文件",
			"command": "C:\\msys64\\ucrt64\\bin\\g++.exe",
			"args": [
				"-std=c++20",
				"-fdiagnostics-color=always",
				"-g",
				"${file}",
				"-o",
				"${fileDirname}\\${fileBasenameNoExtension}.exe"
			],
			"options": {
				"cwd": "${fileDirname}"
			},
			"problemMatcher": [
				"$gcc"
			],
			"group": {
				"kind": "build",
				"isDefault": true
			},
			"detail": "编译器: C:\\msys64\\ucrt64\\bin\\g++.exe"
		}
	]
}
```

### （4）运行程序

当前文件选择一个程序文件，执行命令：

- 方法1：点击菜单栏中`终端`，`以非调试模式运行`命令
- 方法2：文件标签页右侧，点击播放按钮右侧向下箭头，运行C/C++文件

运行结果就是会有对应打印。

## 步骤6：创建Launch

打开`helloC.c`文件为当前文件，点击文件标签页右侧，齿轮按钮（即`添加调试配置`)，选择

- `C/C++: gcc.exe 构建和调试活动文件 preLaunchTask: C/C++: gcc.exe 生成活动文件已配置的任务(编译器: C:\msys64\ucrt64\bin\gcc.exe)`

生成`.vscode\launch.json`文件，切换回`helloCpp.cpp`文件为当前文件，再次点击齿轮，选择：

- `C/C++: g++.exe 构建和调试活动文件 preLaunchTask: C/C++: g++.exe 生成活动文件最近使用的任务 (编译器: C:\msys64\ucrt64\bin\g++.exe)`

进入调试方法：

- 方法1：点击对应文件右侧，播放按钮右侧向下箭头，选择“调试C/C++文件”，即可进入调试窗口。

- 方法2：
  - `Ctrl+Shift+D`弹出窗口，
  - 点击窗口最上方的下拉窗口，选择"C/C++: gcc.exe 构建和调试活动文件"或者"C/C++: gcc.exe 构建和调试活动文件"，
  - 启动调试的三种方式
    - 点击下拉窗口左侧播放按钮
    - F5快捷键
    - 菜单栏中`运行`，`启动调试命令。

官方介绍：https://code.visualstudio.com/docs/cpp/config-mingw#_customize-debugging-with-launchjson

[.vscode\tasks.json](.vscode\tasks.json)

```json
{
	"version": "2.0.0",
	"tasks": [
		{
			"type": "cppbuild",
			"label": "C/C++: gcc.exe 生成活动文件",
			"command": "C:\\msys64\\ucrt64\\bin\\gcc.exe",
			"args": [
				"-fdiagnostics-color=always",
				"-g",
				"${file}",
				"-o",
				"${fileDirname}\\${fileBasenameNoExtension}.exe"
			],
			"options": {
				"cwd": "${fileDirname}"
			},
			"problemMatcher": [
				"$gcc"
			],
			"group": "build",
			"detail": "编译器: C:\\msys64\\ucrt64\\bin\\gcc.exe"
		},
		{
			"type": "cppbuild",
			"label": "C/C++: g++.exe 生成活动文件",
			"command": "C:\\msys64\\ucrt64\\bin\\g++.exe",
			"args": [
				"-std=c++20",
				"-fdiagnostics-color=always",
				"-g",
				"${file}",
				"-o",
				"${fileDirname}\\${fileBasenameNoExtension}.exe"
			],
			"options": {
				"cwd": "${fileDirname}"
			},
			"problemMatcher": [
				"$gcc"
			],
			"group": {
				"kind": "build",
				"isDefault": true
			},
			"detail": "编译器: C:\\msys64\\ucrt64\\bin\\g++.exe"
		}
	]
}
```





# 第1章 初识算法

日常生活中算法：

- 查字典：利用字母有序，采用“二分查找”算法。
- 整理扑克：本质上是“插入排序”算法，在“无序”部分选择抽出一张扑克牌，插入至有序部分的正确位置。
- 货币找零：采取当前看来最好的选择（尽可能用大面额的货币），最终得到了可行的找零方案。

**算法（algorithm）**是在有限时间内解决特定问题的一组指令或操作步骤。

算法特点：

- 问题是**明确**的，包含清晰的输入和输出定义。
- 具有**可行性**，能够在有限步骤、时间和内存空间下完成。
- 各步骤都有**确定的含义**，在相同的输入和运行条件下，输出始终相同。

**数据结构（data structure）**是组织和存储数据的方式，涵盖数据内容、数据之间关系和数据操作方法。

数据结构的设计目标：

- 空间占用尽量少。
- 数据操作尽可能快速，涵盖数据访问、添加、删除、更新等。
- 提供**简洁的数据表示和逻辑信息**，以便算法高效运行。

数据结构设计是一个充满权衡的过程，要么省时间，要么省空间。

数据结构与算法的关系：

- 数据结构是算法的基石；提供了结构化存储的数据，以及操作数据的方法。
- 算法为数据结构注入生命力，数据结合算法才能解决特定问题。
- 算法通常可以基于不同的数据结构实现。





# 第2章 复杂度分析

## 2.1 算法效率评估

算法设计的两个层面的目标：

- 找到问题解法
- 寻求最优解法，即找到尽可能高效的算法。

衡量算法优劣的两个维度：

- 时间效率
- 空间效率

简而言之，我们的目标是设计“既快又省”的数据结构与算法。

效率评估方法主要分为两种

- 实际测试。
- 理论估算。

实际测试能够反映真实情况，但也存在较大的局限性。

- 难以排除测试环境的干扰因素。
- 展开完整测试非常耗费资源。

**渐近复杂度分析（asymptotic complexity analysis）**，简称复杂度分析，描述了随着输入数据规模的增加，算法执行所需时间和空间的增长趋势。



## 2.2 迭代与递归

在程序中实现重复执行任务的方法：

- 迭代
- 递归

### 2.2.1 迭代

#### （1）for循环

`for`循环是最常见的迭代形式之一，适合在预先知道迭代次数时使用。实现求和$1+2+3+...+n$的代码段（[iteration.cpp](01_code_cpp\01_chapter_computational_complexity\iteration.cpp)）：

```c++
/* for 循环*/
int forloop(int n)
{
    int res = 0;
    // 循环求和 1, 2, 3, ..., n
    for (int i = 1; i <= n; i++)
    {
        res += i;
    }
    return res;
}
```

求和函数的操作数量与输入数据大小$n$成正比，或者说算法运行时间和$n$成“**线性关系**”。

#### （2）while循环

`while`循环与`for`循环类似。实现求和$1+2+3+...+n$的代码段（[iteration.cpp](01_code_cpp\01_chapter_computational_complexity\iteration.cpp)）：

```c++
/* while 循环 */
int whileloop(int n)
{
    int res = 0;
    int i = 1;      // 初始化条件变量
    // 循环求和 1, 2, 3, ..., n
    while (i <= n)
    {
        res += i;
        i++;        // 更新条件变量
    }
    return res;
}
```

`while`循环比`for`循环可以更自由地设计条件变量的初始化和更新步骤，代码如下（[iteration.cpp](01_code_cpp\01_chapter_computational_complexity\iteration.cpp)）：

```c++
/* while 循环（更新两次）*/
int whileloop_twice(int n)
{
    int res = 0;
    int i = 1;      // 初始化条件变量
    // 循环求和 1, 4, 10, ...
    while (i <= n)
    {
        res += i;
        // 更新条件变量
        i++;    
        i *= 2;    
    }
    return res;
}
```

总的来说，`for`循环的代码更加紧凑，`while`循环更加灵活。

#### （3）嵌套循环

嵌套循环一个循环结构内嵌套另一个循环结构，函数的操作数量与$n^2$成正比，或者说算法运行时间和输入数据大小$n$成“平方关系”。

双重循环的代码块（[iteration.cpp](01_code_cpp\01_chapter_computational_complexity\iteration.cpp)）：

```c++
/* 双层 for 循环 */
string nestedForLoop(int n)
{
    ostringstream res;
    // 循环 i = 1, 2, ..., n-1, n
    for (int i = 1; i <= n; ++i)
    {
        res << "    ";
        // 循环 j = 1, 2, ..., n-1, n
        for (int j = 1; j <= n; ++j)
        {
            res << "(" << i << ", " << j << "), ";
        }
        res << "\n";
    }
    return res.str();
}
```

我们可以继续添加嵌套循环，每一次嵌套都是一次“升维”。

#### （4）注意事项-关于中文编码

Windows的PowerShell和cmd环境使用的是GBK编码，

```shel
PS C:\Users\xxx> chcp
活动代码页: 936
```

`936`表示编码是GBK；`65001`表示UTF-8。

为了程序运行可以匹配编码，代码中增加适配代码（[iteration.cpp](01_code_cpp\01_chapter_computational_complexity\iteration.cpp)）：

```c++
/* 在windows上，增加的包含头文件 */
#ifdef _WIN32
#include <windows.h>
#endif

/* main函数运行时，设置编码为UTF-8 */
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码
    SetConsoleOutputCP(65001); 
#endif
```

测试代码如下（[iteration.cpp](01_code_cpp\01_chapter_computational_complexity\iteration.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <sstream>
using namespace std;

/* Driver code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码
    SetConsoleOutputCP(65001); 
#endif
    int n = 10;
    int res = 0;

    res = forloop(n);
    cout << "\nfor 循环的求和结果 res = " << res << endl;

    res = whileloop(n);
    cout << "\nwhile 循环的求和结果 res = " << res << endl;

    res = whileloop_twice(n);
    cout << "\nwhile 循环（更新两次）的求和结果 res = " << res << endl;

    string nestedRes = nestedForLoop(4);
    cout << "\n双层 for 循环的结果 nestedRes = \n" << nestedRes << endl;

    return 0;
}
```





### 2.2.2 递归

**递归（recursion）**是一种算法策略，通过函数调用自身来解决问题。

递归三要素：

- 终止条件：由“递”转“归”。
- 递归调用
- 返回结果。

#### （1）调用栈

调用函数`recursion`完成$1+2+3+...+n$计算，代码如下（[recursion.cpp](01_code_cpp\01_chapter_computational_complexity\recursion.cpp#20)）：

```c++
/* 递归求和函数 */
int recur(int n)
{
    // 终止条件
    if (n == 1)
        return 1;
    // 递：递归调用
    int res = recur(n - 1);
    // 归：返回结果
    return n + res;
}
```

递归函数每次调用自身时，系统都会为新开启的函数分配内存。

- 递归通常比迭代更加耗费内存空间。
- 递归通常比循环多了函数调用的时间开销，效率更低。

在触发终止条件前，同时存在$n$个未返回的递归函数，递归深度为$n$。

编程语言允许的递归深度通常是有限的，过深的递归可能导致栈溢出错误。

#### （2）尾递归

**尾递归（tail recursion）**是函数在返回前的最后一步才进行递归调用。编译器优化后，跟迭代时间效率相当。

普通递归需要保存上一层调用的上下文。

尾递归的递归调用是函数返回前的最后一个操作，不需要保存上一次上下文。

计算$1+2+3+...+n$的尾递归形式，代码在如下（[recursion.cpp](01_code_cpp\01_chapter_computational_complexity\recursion.cpp#20)）：

```c++
/* 尾递归求和函数 */
int tailRecur(int n, int res)
{
    // 终止条件
    if (n == 1)
        return res + 1;
    // 尾递归调用
    return tailRecur(n - 1, res + n);
}
```

#### （3）递归树

当处理与“分治”相关的算法问题时，递归往往比迭代的思路更加直观、代码更加易读。以“斐波那契数列”为例。

>给定一个斐波那契数列$0,1,1,2,3,5,8,13,...$，求该数列的第$n$个数字。

设斐波那契数列的第$n$个数字为$f(n)$，易得两个结论。

- 数列的前两个数字为$f(1)=0$和$f(2)=1$。
- 数列的每个书等于前两个数字的和，即$f(n)=f(n-1)+f(n-2)$。

按照递推关系进行递归调用，将前两个数字作为终止条件，计算第$n$个数字的代码段（[recursion.cpp](01_code_cpp\01_chapter_computational_complexity\recursion.cpp#20)）：

```c++
/* 斐波那契数列：递归 */
int fib(int n)
{
    // 终止条件 f(1) = 0, f(2) = 1
    if (n == 1 || n == 2)
        return n-1;
    // 递归调用 f(n) = f(n-1) + f(n-2)
    int res = fib(n - 1) + fib(n - 2);
    // 返回结果 f(n)
    return res;
}
```

在函数内递归调用了两个函数，这意味着从一个调用产生了两个调用分支，最终将产生一棵层数为$n$的**递归树（recursion tree）**。

#### （4）迭代实现递归

求和操作在递归的“归”阶段进行。这意味着最初被调用的函数实际上是最后完成其求和操作的，**这种工作机制与栈的“先入后出”原则异曲同工。**

我们可以使用一个显式的栈来模拟调用栈的行为，从而将递归转化为迭代形式（[recursion.cpp](01_code_cpp\01_chapter_computational_complexity\recursion.cpp#20)）：

```c++
/* 使用迭代模拟递归 */
int forLoopRecur(int n)
{
    // 使用一个显式的栈来模拟系统调用栈
    stack<int> stack;
    int res = 0;
    // 递：递归调用
    for (int i = n; i > 0; i--) {
        // 通过“入栈操作”模拟“递”
        stack.push(i);
    }
    // 归：返回结果
    while (!stack.empty()) {
        // 通过“出栈操作”模拟“归”
        res += stack.top();
        stack.pop();
    }
    // res = 1+2+3+...+n
    return res;
}
```

选择迭代还是递归取决于特定问题的性质。

#### （5）递归总结

从本质上看，递归体现了**“将问题分解为更小子问题”**的思维范式，这种分治策略至关重要。

- 从算法角度看，搜索、排序、回溯、分治、动态规划等许多重要算法策略直接或间接地应用了这种思维方式。
- 从数据结构角度看，递归天然适合处理链表、树和图的相关问题，因为它们非常适合用分治思想进行分析。

#### （6）测试代码

测试代码（[recursion.cpp](01_code_cpp\01_chapter_computational_complexity\recursion.cpp#20)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <stack>
using namespace std;

/* Driver code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码
    SetConsoleOutputCP(65001); 
#endif
    int n = 5;
    int res = 0;

    res = recur(n);
    cout << "\n递归函数的求和结果 res = " << res << endl;
    
    res = tailRecur(n, 0);
    cout << "\n尾递归函数的求和结果 res = " << res << endl;

    res = fib(n);
    cout << "\n斐波那契数列的第 " << n << " 项的值 res = " << res << endl;

    res = forLoopRecur(n);
    cout << "\n使用迭代模拟递归的求和结果 res = " << res << endl;
    
    return 0;
}
```

## 2.3 时间复杂度

### 2.3.1 统计运行时间

如何统计算法的运行时间：

- 确定运行平台
- 评估各种计算操作所需的运行时间
- 统计代码中所有的计算操作

以下代码中，输入数据大小为$n$：

```c++
// 在某运行平台下
void algorithm(int n) {
    int a = 2;  // 1 ns
    a = a + 1;  // 1 ns
    a = a * 2;  // 10 ns
    // 循环 n 次
    for (int i = 0; i < n; i++) {  // 1 ns
        cout << 0 << endl;         // 5 ns
    }
}
```

可以得到算法的运行时间为：
$$
1+1+10+(1+5) \times n = 6n+12
$$
**统计算法的运行时间既不合理也不现实**：

- 预估需要绑定平台、
- 每种操作的运行时间不确定。

### 2.3.2 统计时间增长趋势

**时间复杂度分析统计算法运行时间随着数据量变大时的增长趋势**。

假设输入数据大小为$n$，给定三个算法`A`、`B`和`C` ：

```c++
// 算法 A 的时间复杂度：常数阶
void algorithm_A(int n) {
    cout << 0 << endl;
}
// 算法 B 的时间复杂度：线性阶
void algorithm_B(int n) {
    for (int i = 0; i < n; i++) {
        cout << 0 << endl;
    }
}
// 算法 C 的时间复杂度：常数阶
void algorithm_C(int n) {
    for (int i = 0; i < 1000000; i++) {
        cout << 0 << endl;
    }
}
```

以上三个算法函数的时间复杂度：

- 算法A只有$1$个打印操作，算法时间不随$n$的增大而增大，算法的时间复杂度为“常数阶”。
- 算法B中的打印操作需要循环$n$次，算法运行时间随着$n$增大呈线性增长。算法的时间复杂度被称为“线性阶”。
- 算法C中的打印操作需要循环$1000000$次，算法时间不随$n$的增大而增大，算法的时间复杂度为“常数阶”。

相较于直接统计算法的运行时间，时间复杂度分析的特点：

- 时间复杂度能够有效评估算法效率。只要输入大小$n$足够大，复杂度为“常数阶”的算法一定优于“线性阶”的算法。
- 时间复杂度的推算方法更简便。将“计算操作运行时间统计”简化为“计算操作数量统计”。
- 时间复杂度也存在一定的局限性。
  - 算法A和C虽然时间复杂度相同，但运行时间差别较大。
  - 算放B的时间复杂度比算法C高，但当$n$较小时，算法B优于算法C。

### 2.3.3 函数渐变上限

给定一个输入大小为$n$的函数：

```c++
void algorithm(int n) {
    int a = 1;  // +1
    a = a + 1;  // +1
    a = a * 2;  // +1
    // 循环 n 次
    for (int i = 0; i < n; i++) { // +1（每轮都执行 i ++）
        cout << 0 << endl;    // +1
    }
}
```

以上函数的操作数量为：
$$
T(n)=3+2n
$$
$T(n)$是一次函数，说明其运行时间的增长趋势是线性的，因此它的时间复杂度是线性阶。

时间复杂度分析本质上是计算“操作数量$T(n)$”的**渐近上界（asymptotic upper bound）**，用大$O$记号（big-O notation），即$O(n)$表示。

函数渐近上界定义：

>  若存在正实数 $c$ 和实数 $n_0$，使得对于所有的 $n > n_0$，均有 $T(n) \le c \cdot f(n)$，则可认为 $f(n)$ 给出了 $T(n)$ 的一个渐近上界，记为 $T(n) = O(f(n))$。

### 2.3.4 函数渐进上限推算方法

#### 步骤1：统计操作数量

判断渐近上界：

- 忽略$T(n)$中与$n$无关的常数
- 省略$n$前的所有系数
- 循环嵌套时使用乘法

给定例子：

```c++
void algorithm(int n) {
    int a = 1;  // +0（技巧 1）
    a = a + n;  // +0（技巧 1）
    // +n（技巧 2）
    for (int i = 0; i < 5 * n + 1; i++) {
        cout << 0 << endl;
    }
    // +n*n（技巧 3）
    for (int i = 0; i < 2 * n; i++) {
        for (int j = 0; j < n + 1; j++) {
            cout << 0 << endl;
        }
    }
}
```

完整统计操作数量：
$$
\begin{aligned}
T(n) &= 2n(n+1)+5n+1+2 \\
     &= 2n^2+7n+3
\end{aligned}
$$
简化统计：
$$
T(n)=n^2+n
$$

#### 步骤2：判断渐近上界

时间复杂度由$T(n)$中最高阶的项来决定。当$n$趋向于无穷，最高阶的项将发挥主导作用。

不同操作数量对应的时间复杂度：

| 操作数量 $T(n)$        | 时间复杂度 $O(f(n))$ |
| :--------------------- | :------------------- |
| 100000                 | $O(1)$               |
| $3n + 2$               | $O(n)$               |
| $2n^2 + 3n + 2$        | $O(n^2)$             |
| $n^3 + 10000n^2$       | $O(n^3)$             |
| $2^n + 10000n^{10000}$ | $O(2^n)$             |

### 2.3.5 常见类型

设输入数据大小为$n$，时间复杂度从低到高排列：
$$
$O(1) < O(\log n) < O(n) < O(n \log n) < O(n^2) < O(2^n) < O(n!) \\
常数阶 < 对数阶 < 线性阶 < 线性对数阶 < 平方阶 < 指数阶 < 阶乘阶
$$

#### （1）常数阶 $O(1)$

常数阶的操作数量与输入数据大小 $n$ 无关，即不随着 $n$ 的变化而变化。

[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)中代码段：

```c++
/* 常数阶 */
int constant(int n) {
    int count = 0;
    int size = 100000;
    for (int i = 0; i < size; i++)
        count++;
    // 操作数不随输入规模 n 的变化而变化
    return count;
}
```

#### （2）线性阶$O(n)$

线性阶的操作数量相对于输入数据大小$n$ 以线性级别增长。线性阶通常出现在单层循环中（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 线性阶 */
int linear(int n) {
    int count = 0;
    for (int i = 0; i < n; i++)
        count++;
    return count;
}
```

遍历数组和遍历链表等操纵的时间复杂度为$O(n)$，其中$n$为数组或链表的长度（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 线性阶（遍历数组） */
int arrayTraversal(vector<int> &nums) {
    int count = 0;
    // 循环次数与数组长度 n 成正比
    for (int num : nums) {
        count++;
    }
    return count;
}
```

输入数据大小$n$根据输入数据的类型确定，可能是输入变量$n$，也可能是输入数组或链表的长度$n$。

#### （3）平方阶$O(n^2)$

平方阶的操作数量相对于输入数据大小$n$以平方级别增长，通常出险在嵌套循环，且内外层循环的时间复杂度均为$O(n)$。演示代码如下（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 平方阶 */
int quadratic(int n) {
    int count = 0;
    // 循环次数与数据大小 n 成平方关系
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            count++;
        }
    }
    return count;
}
```

冒泡排序为例，代码如下（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）。外层循环执行$n-1$次，内层循环执行$n-1$、$n-2$、$...$、$2$、$1$次，平均为$n/2$次。因此时间复杂度为$O((n-1)n/2)=O(n^2)$。

```c++
/* 平方阶（冒泡排序） */
int bubbleSort(vector<int> &nums)
{
    int count = 0;
    int n = nums.size();
    // 外循环：未排序区间为 [0, i]
    for (int i = 0; i < n; i++)
    {
        // 内循环：将未排序区间 [0, i] 中的最大元素交换至该区间的最右端
        for (int j = 0; j < n - 1; j++)
        {
            if (nums[j] > nums[j + 1])
            {
                swap(nums[j], nums[j + 1]); // 交换 nums[j] 与 nums[j + 1]
                count += 3;                 // 元素交换包含 3 个单元操作
            }
        }
    }
    return count;
}
```

#### （4）指数阶$O(2^n)$

生物学的“细胞分裂”是指数阶增长的典型例子，每个细胞每次一分为2。输入$n$表示分裂轮数，返回分裂总次数`count`。代码如下（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 指数阶（循环实现） */
int exponential(int n) {
    int count = 0, base = 1;
    // 细胞每轮一分为二，形成数列 1, 2, 4, 8, ..., 2^(n-1)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < base; j++) {
            count++;
        }
        base *= 2;
    }
    // count = 1 + 2 + 4 + 8 + .. + 2^(n-1) = 2^n - 1
    return count;
}
```

指数阶常出现于递归函数中。递归一分为二，经过$n$次分裂后停止。代码如下（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 指数阶（递归实现） */
int expRecur(int n) {
    if (n == 1)
        return 1;
    return expRecur(n - 1) + expRecur(n - 1) + 1;
}
```

**指数阶在穷举法（暴力搜索、回溯等）中比较常见，但不可接受，通常使用动态规划或贪心算法等解决**。

#### （5）对数阶$O(\log n)$

对数阶反映了“每轮缩减到一半”的情况。操作次数是$\log_2n$，即$2^n$的反函数。其既有循环实现方式，也有递归实现方式。代码如下（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 对数阶（循环实现） */
int logarithmic(int n) {
    int count = 0;
    while (n > 1) {
        n = n / 2;
        count++;
    }
    return count;
}

/* 对数阶（递归实现） */
int logRecur(int n) {
    if (n <= 1)
        return 0;
    return logRecur(n / 2) + 1;
}
```

"一分为$m$"对应的时间复杂度为$O(\log_m n)$，在不影响复杂度的前提下，可以记为$O(\log n)$，因为可以通过换底公式得：
$$
O(\log_m n) = O(\log_k n / \log_k m) = O(\log_k n)
$$

#### （6）线性对数阶$O(n \log n)$

线性对数阶常出现于嵌套循环中，两层循环的时间复杂度分别为$O(\log n)$和$O(n)$。

主流排序算法的时间复杂度通常为$O(n \log n)$，例如快速排序、归并排序、堆排序等。

二叉树的每一层的操作总数都为$n$，树共有$\log n + 1$层，代码如下（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 线性对数阶 */
int linearLogRecur(int n) {
    if (n <= 1)
        return 1;
    // n 一分为 2,左右子树大小为 n/2
    int count = linearLogRecur(n / 2) + linearLogRecur(n / 2);
    // 每一层操作总数为 n
    for (int i = 0; i < n; i++) {
        count++;
    }
    return count;
}
```

#### （7）阶乘阶 $O(n!)$

阶乘阶对应数学上的“全排列”问题。给定 $n$ 个互不重复的元素，求其所有可能的排列方案，方案数量为：
$$
n! = n \times (n-1) \times (n-2) \times \cdots \times 2 \times 1
$$
阶乘通常使用递归实现。代码如下（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 阶乘阶（递归实现） */
int factorialRecur(int n) {
    if (n == 0)
        return 1;
    int count = 0;
    // 从 1 个分裂出 n 个
    for (int i = 0; i < n; i++) {
        count += factorialRecur(n - 1);
    }
    return count;
}
```

#### （8）驱动测试程序

代码如下（[time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\time_complexity.cpp)）：

```c++
/* 包含的头文件 */
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <vector>
using namespace std;

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码
    SetConsoleOutputCP(65001); 
#endif

    int n = 10;
    cout << "输入数据大小 n = " << n << endl;

    int count = constant(n);
    cout << "常数阶的操作数量 = " << count << endl;

    count = linear(n);
    cout << "线性阶的操作数量 = " << count << endl;
    vector<int> array(n);
    count = arrayTraversal(array);
    cout << "线性阶（遍历数组）的操作数量 = " << count << endl;

    count = quadratic(n);
    cout << "平方阶的操作数量 = " << count << endl; 
    vector<int> nums(n);
    for (int i = 0; i < n; i++)
        nums[i] = n - i; // [n,n-1,...,2,1]
    count = bubbleSort(nums); 
    cout << "平方阶（冒泡排序）的操作数量 = " << count << endl;

    count = exponential(n);
    cout << "指数阶（循环实现）的操作数量 = " << count << endl;
    count = expRecur(n);
    cout << "指数阶（递归实现）的操作数量 = " << count << endl;

    count = logarithmic(n);
    cout << "对数阶（循环实现）的操作数量 = " << count << endl;
    count = logRecur(n);
    cout << "对数阶（递归实现）的操作数量 = " << count << endl;

    count = linearLogRecur(n);
    cout << "线性对数阶的操作数量 = " << count << endl; 

    count = factorialRecur(n);
    cout << "阶乘阶的操作数量 = " << count << endl; 

    return 0;
}
```

### 2.3.6 最差、最佳、平均时间复杂度

算法的时间效率往往不是固定的，而是与输入数据的分布有关。

“最差时间复杂度”对应函数渐近上界，使用大$O$记号表示。

“最佳时间复杂度”对应函数渐近下界，用$\Omega$记号表示。

最差时间复杂度更为实用，因为它给出了一个效率安全值。

平均时间复杂度可以体现算法在随机输入数据下的运行效率，用$\Theta$记号来表示，但很难分析出在数据分布下的整体数学期望。

[worst_best_time_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\worst_best_time_complexity.cpp)是在数组中，随机寻找数字1所在位置的代码：

```c++
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
using namespace std;

/* 生成一个数组，元素为 { 1, 2, ..., n }，顺序被打乱 */
vector<int> readomNumbers(int n)
{
    vector<int> nums(n);
    // 生成数组 nums = { 1, 2, 3, ..., n }
    for (int i = 0; i < n; i++)
    {
        nums[i] = i + 1;
    }
    // 使用系统时间生成随机种子
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    // 打乱数组 nums 的顺序
    shuffle(nums.begin(), nums.end(), default_random_engine(seed));
    return nums;
}

/* 查找数组 nums 中数字 1 所在索引 */
int findOne(const vector<int> &nums)
{
    for (int i = 0; i < nums.size(); i++)
    {
        // 当元素 1 在数组头部时，达到最佳时间复杂度 O(1)
        // 当元素 1 在数组尾部时，达到最差时间复杂度 O(n)
        if (nums[i] == 1)
            return i;
    }
    return -1; // 如果没有找到数字 1，返回 -1
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码
    SetConsoleOutputCP(65001);
#endif

    for (int i = 0; i < 200; i++)
    {
        int n = 100;
        vector<int> nums = readomNumbers(n);
        int index = findOne(nums);
        cout << "\n数组 [1, 2, ..., n] 被打乱后 = ";
        
        // 打印向量内容
        cout << "[ "; 
        for (const auto &num: nums) {
            if(&num != &nums[0])
            {
                cout << ", ";
            }
            cout << num;
        }
        cout << "]\n";

        cout << "数字 1 的索引为 " << index << endl;
    }

    return 0;
}
```



## 2.4 空间复杂度

**空间复杂度（space complexity）**用于衡量算法占用内存空间随着数据量变大时的增长趋势。

### 2.4.1 算法相关空间

内存空间包括：

- 输入空间
- 暂存空间
  - 暂存数据
  - 栈帧空间
  - 指令空间
- 输出空间

空间复杂度时，我们通常统计暂存数据、栈帧空间和输出数据三部分。相关代码如下：

```c++
/* 结构体 */
struct Node {
    int val;
    Node *next;
    Node(int x) : val(x), next(nullptr) {}
};

/* 函数 */
int func() {
    // 执行某些操作...
    return 0;
}

int algorithm(int n) {        // 输入数据
    const int a = 0;          // 暂存数据（常量）
    int b = 0;                // 暂存数据（变量）
    Node* node = new Node(0); // 暂存数据（对象）
    int c = func();           // 栈帧空间（调用函数）
    return a + b + c;         // 输出数据
}
```

### 2.4.2 推算方法

我们通常只关注最差空间复杂度。最差空间复杂度中的“最差”有两层含义：

- 以最差输入数据为准：当$n<10$时是$O(1)$；当$n>10$时是$O(n)$；因此最差空间复杂度为$O(n)$。
- 以算法运行中的峰值内存为准

```c++
void algorithm(int n) {
    int a = 0;               // O(1)
    vector<int> b(10000);    // O(1)
    if (n > 10)
        vector<int> nums(n); // O(n)
}
```

在递归函数中，需要注意统计栈帧空间。

- 函数`loop()`在循环中调用$n$次`func()`函数，每次都返回释放栈帧空间，所以空间复杂度为$O(1)$。
- 递归函数`recur()`在运行过程中会同时存在$n$个未返回的`recur() `，从而占用$O(n)$的栈帧空间。

```c++
int func() {
    // 执行某些操作
    return 0;
}
/* 循环的空间复杂度为 O(1) */
void loop(int n) {
    for (int i = 0; i < n; i++) {
        func();
    }
}
/* 递归的空间复杂度为 O(n) */
void recur(int n) {
    if (n == 1) return;
    recur(n - 1);
}
```

### 2.4.3 常见类型

空间复杂度类型（从低到高排列）:
$$
O(1) < O(\log n) < O(n) < O(n^2) < O(2^n)\\
常数阶 < 对数阶 < 线性阶 < 平方阶 < 指数阶
$$

#### （1）常数阶 $O(1)$

常数阶常见于数量与输入数据大小$n$无关的常量、变量、对象。代码如下（[space_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\space_complexity.cpp)）：

```c++
/* 函数 */
int func()
{
    // 执行某些操作
    return 0;
}

/* 常数阶 */
void constant(int n)
{
    // 常量、变量、对象占用 O(1) 空间
    const int a = 0;
    int b = 0;
    vector<int> nums(10000);
    ListNode node(0);
    // 循环中的变量占用 O(1) 空间
    for (int i = 0; i < n; i++)
    {
        int c = 0;
    }
    // 循环中的函数占用 O(1) 空间
    for (int i = 0; i < n; i++)
    {
        func();
    }
}
```

#### （2）线性阶$O(n)$

线性阶常见于元素数量与$n$成正比的数组、链表、栈、队列等。

此函数的递归深度为$n$，即同时存在$n$个未返回的`linear_recur()`函数，使用$O(n)$大小的栈帧空间。

代码如下（[space_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\space_complexity.cpp)）：

```c++
/* 线性阶 */
void linear(int n) {
    // 长度为 n 的数组占用 O(n) 空间
    vector<int> nums(n);
    // 长度为 n 的列表占用 O(n) 空间
    vector<ListNode> nodes;
    for (int i = 0; i < n; i++) {
        nodes.push_back(ListNode(i));
    }
    // 长度为 n 的哈希表占用 O(n) 空间
    unordered_map<int, string> map;
    for (int i = 0; i < n; i++) {
        map[i] = to_string(i);
    }
}

/* 线性阶（递归实现） */
void linearRecur(int n) {
    cout << "递归 n = " << n << endl;
    if (n == 1)
        return;
    linearRecur(n - 1);
}

```

#### （3）平方阶$O(n^2)$

平方阶常见于矩阵和图，元素数量与$n$成平方关系。

递归函数的递归深度为 $n$，在每个递归函数中都初始化了一个数组，长度分别为 $n$、$n-1$、$\ldots$、$2$、$1$，平均长度为 $n/2$，因此总体占用 $O(n^2)$ 空间。

代码如下（[space_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\space_complexity.cpp)）：

```c++
/* 平方阶 */
void quadratic(int n) {
    // 二维列表占用 O(n^2) 空间
    vector<vector<int>> numMatrix;
    for (int i = 0; i < n; i++) {
        vector<int> tmp;
        for (int j = 0; j < n; j++) {
            tmp.push_back(0);
        }
        numMatrix.push_back(tmp);
    }
}

/* 平方阶（递归实现） */
int quadraticRecur(int n) {
    if (n <= 0)
        return 0;
    vector<int> nums(n);
    cout << "递归 n = " << n << " 中的 nums 长度 = " << nums.size() << endl;
    return quadraticRecur(n - 1);
}
```

#### （4）指数阶$O(2^n)$

指数阶常见于二叉树。层数为$n$的“满二叉树”的节点数量为$2^n-1$，占用$O(2^n)$空间，代码如下（[space_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\space_complexity.cpp)）：

```c++
/* 指数阶（建立满二叉树） */
TreeNode *buildTree(int n) {
    if (n == 0)
        return nullptr;
    TreeNode *root = new TreeNode(0);
    root->left = buildTree(n - 1);
    root->right = buildTree(n - 1);
    return root;
}
```

#### （5）对数阶$O(\log n)$

- 分治算法，输入长度为$n$的数组，递归形成$\log n$的递归树，使用$O(\log n)$的栈帧空间。
- 数字转化为字符串，输入正整数$n$，它的位数是$\lfloor \log_{10} n \rfloor +1$。字符，即字符长度，因此空间复杂度为$O(\log_{10} n)=O(\log n)$。

#### （6）测试代码

代码如下（[space_complexity.cpp](01_code_cpp\01_chapter_computational_complexity\space_complexity.cpp)）：

```c++
/* 包含的头文件 */
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

/* 链表节点 */
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {
    }
};

/* 二叉树节点结构体 */
struct TreeNode {
    int val{};
    int height = 0;
    TreeNode *parent{};
    TreeNode *left{};
    TreeNode *right{};
    TreeNode() = default;
    explicit TreeNode(int x, TreeNode *parent = nullptr) : val(x), parent(parent) {
    }
};

/* 打印树的根节点值 */
// https://www.techiedelight.com/c-program-print-binary-tree/
struct Trunk
{
    Trunk *prev;
    string str;
 
    Trunk(Trunk *prev, string str)
    {
        this->prev = prev;
        this->str = str;
    }
};
 
// Helper function to print branches of the binary tree
void showTrunks(Trunk *p)
{
    if (p == nullptr) {
        return;
    }
 
    showTrunks(p->prev);
    cout << p->str;
}
 
void printTree(TreeNode* root, Trunk *prev, bool isRight)
{
    if (root == nullptr) {
        return;
    }
 
    string prev_str = "    ";
    Trunk *trunk = new Trunk(prev, prev_str);
 
    printTree(root->right, trunk, true);
 
    if (!prev) {
        trunk->str = "———";
    }
    else if (isRight)
    {
        trunk->str = ".——";
        prev_str = "   |";
    }
    else {
        trunk->str = "`——";
        prev->str = prev_str;
    }
 
    showTrunks(trunk);
    cout << " " << root->val << endl;
 
    if (prev) {
        prev->str = prev_str;
    }
    trunk->str = "   |";
 
    printTree(root->left, trunk, false);
}

/* 释放二叉树内存 */
void freeMemoryTree(TreeNode *root) {
    if (root == nullptr)
        return;
    freeMemoryTree(root->left);
    freeMemoryTree(root->right);
    delete root;
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // Set the console output code page to UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n = 5;
    // 常数阶
    cout << "常数阶 O(1)：" << endl;
    constant(n);

    // 线性阶
    cout << "线性阶 O(n)：" << endl;
    linear(n);
    linearRecur(n);

    // 平方阶
    cout << "平方阶 O(n^2)：" << endl;
    quadratic(n);
    quadraticRecur(n);

    // 指数阶
    cout << "指数阶 O(2^n)：" << endl;
    TreeNode *root = buildTree(n);
    // 打印树的根节点值
    printTree(root, nullptr, false);
    // 释放树节点的内存
    freeMemoryTree(root);
    
    return 0;
}
```



## 2.5 权衡时间与空间

降低时间复杂度通常需要以提升空间复杂度为代价，反之亦然。

在实际应用中，大部分情况会选择牺牲空间换时间。例如数据库索引。

在空间资源宝贵的场景，也会选择牺牲时间换空间。例如在嵌入式开发中。





# 第3章 数据结构

## 3.1 数据结构分类

常见的数据结构包括数组、链表、栈、队列、哈希表、树、堆、图，它们可以从“逻辑结构”和“物理结构”两个维度进行分类。

### 3.1.1逻辑结构：线性与非线性

逻辑结构揭示了数据元素之间的逻辑关系。

- 线性数据结构：数组、链表、栈、队列、哈希表，元素之间是**一对一的顺序关系**。
- 非线性数据结构：
  - 树形结构：树、堆、哈希表，元素之间是一对多的关系。
  - 网状结构：图，元素之间是多对多的关系。

（哈希表底层是数组；通过链表和树替换哈希桶来解决哈希冲突问题。）

### 3.1.2 物理结构：连续与分散

当算法程序运行时，正在处理的数据主要存储在内存中。

系统通过内存地址来访问目标位置的数据。

物理结构反映了数据在计算机内存中的存储方式：

- 基于连续空间存储（数组）实现：栈、队列、哈希表、树、堆、图、矩阵、张量（维度$\ge3$的数组）等。
- 基于分散空间存储（链表）实现：栈、队列、哈希表、树、堆、图等。

静态数据结构：数组

动态数据结构：链表



## 3.2 基本数据类型

基本数据类型的占用空间和取值范围：

| 类型   | 符号   | 占用空间 | 最小值                   | 最大值                  | 默认值 |
| :----- | :----- | :------- | :----------------------- | :---------------------- | :----- |
| 整数   | byte   | 1字节    | $-2^7$ (-128)            | $2^7 - 1$ (127)         | 0      |
|        | short  | 2字节    | $-2^{15}$                | $2^{15} - 1$            | 0      |
|        | int    | 4字节    | $-2^{31}$                | $2^{31} - 1$            | 0      |
|        | long   | 8字节    | $-2^{63}$                | $2^{63} - 1$            | 0      |
| 浮点数 | float  | 4字节    | $1.175 \times 10^{-38}$  | $3.403 \times 10^{38}$  | 0.0f   |
|        | double | 8字节    | $2.225 \times 10^{-308}$ | $1.798 \times 10^{308}$ | 0.0    |
| 字符   | char   | 2字节    | 0                        | $2^{16} - 1$            | 0      |
| 布尔   | bool   | 1字节    | false                    | true                    | false  |

基本数据类型提供了数据的“内容类型”，而数据结构提供了数据的“组织方式”。

用相同的数据结构（数组）来存储与表示不同的基本数据类型，包括 `int`、`float`、`char`、`bool` 等。

```c++
// 使用多种基本数据类型来初始化数组
int numbers[5];
float decimals[5];
char characters[5];
bool bools[5];
```



## 3.3 数字编码

### 3.3.1 原码、反码和补码

数字是以“补码”的形式存储在计算机中的。

- 原码：最高位符号位，$0$表示正数，$1$表示负数。其余位表示数字的值。
- 反码：正数的反码与其原码相同，负数的反码是对其原码除符号位外的所有位取反。
- 补码：正数的补码与其原码相同，负数的补码是在其反码的基础上加$1$。

**原码（sign-magnitude）**虽然最直观，但存在一些局限性。一方面，负数的原码不能直接用于运算。原码计算$1+(-2)$的结果为$-3$。
$$
\begin{aligned}
1 + (-2) & \rightarrow 0000\ 0001 + 1000\ 0010 \\
         & = 1000\ 0011 \\
         &\rightarrow -3
\end{aligned}
$$
为解决负数相加，计算机引入**反码（1's complement）**，可以获得正确的数值。
$$
\begin{aligned}
1 + (-2)  & \rightarrow 0000\ 0001\ (\text{原码}) + 1000\ 0010\ (\text{原码}) \\
          & = 0000\ 0001\ (\text{反码}) + 1111\ 1101\ (\text{反码}) \\
          & = 1111\ 1110\ (\text{反码}) \\
          & = 1000\ 0001\ (\text{原码}) \\
          & \rightarrow -1
\end{aligned}
$$
为解决原码和反码的正负零歧义问题，因此计算机进一步引入了**补码（2's complement）**，在负零的反码基础上加$1$会产生进位。
$$
\begin{aligned}
-0 & \rightarrow 1000\ 0000\ (\text{原码}) \\
   & = 1111\ 1111\ (\text{反码}) \\
   & = 1\ 0000\ 0000\ (\text{补码})
\end{aligned}
$$
第9位的$1$会被溢出舍弃，因此正零和负零的补码均为$0000\ 0000$。

补码$1000\ 0000$是一个例外，它并没有对应的原码。计算机规定这个特殊的补码$1000\ 0000$代表 $-128$。

### 3.3.2 浮点数编码

浮点数`float`采用了不同的表示方式。记一个 32 比特长度的二进制数为：
$$
b_{31}b_{30}b_{29}\ldots b_{2}b_{1}b_{0}
$$
根据IEEE 754标准，32-bit长度的 `float` 由以下三个部分构成。

- 符号位$S$：占$1$位，对应$b_{31}$。
- 指数位$E$：占$8$位，对应$b_{30}b_{29}\ldots b_{23}$
- 分数位$N$：占$23$位，对应$b_{22}b_{21}\ldots b_{0}$。

二进制数 `float` 对应值的计算方法为：
$$
\begin{aligned}
\text{val} &= (-1)^{b_{31}} \times 2^{(b_{30}b_{29}\ldots b_{23})_2 - 127} \times (1.b_{22}b_{21}\ldots b_0)_2 \\
&= (-1)^{\text{S}} \times 2^{\text{E}-127} \times (1 + \text{N})
\end{aligned}
$$
其中：
$$
\begin{aligned}
S &\in \{0, 1\}\\
E &\in \{1, 2, \ldots, 254\} \\
(1 + \text{N}) = \left(1 + \sum_{i=1}^{23} b_{23-i} 2^{-i}\right) &\subset [1, 2 - 2^{-23}]
\end{aligned}
$$
例如，二进制数据$0\ \ \ \ \ \ 0111\ 1100\ \ \ \ \ \ 011\ 0000\ 0000\ 0000\ 0000\ 0000$，可得$S = 0, \ E = 124, \ N = 2^{-2} + 2^{-3} = 0.375$，则有：
$$
\text{val} = (-1)^0 \times 2^{124-127} \times (1 + 0.375) = 0.171875
$$
`float`的表示方式包含指数位，导致其取值范围远大于`int` 。尽管浮点数`float`扩展了取值范围，但其副作用是牺牲了精度，数值越大，相邻两个数字之间的差值就会趋向越大。

指数位$E=0$和$E=255$具有特殊含义，次正规数提升了浮点的精度。

|   指数位 E   | 分数位 N = 0 | 分数位 N ≠ 0 | 计算公式                                                     |
| :----------: | :----------: | :----------: | :----------------------------------------------------------- |
|      0       |      ±0      |   次正规数   | $(-1)^{\text{S}} \times 2^{-126} \times (0.\text{N})$        |
| 1, 2, …, 254 |    正规数    |    正规数    | $(-1)^{\text{S}} \times 2^{(\text{E}-127)} \times (1.\text{N})$ |
|     255      |      ±∞      |     NaN      |                                                              |

长度64比特的双精度`double`的三个部分构成。

- 符号位$S$：占$1$位，对应$b_{63}$。
- 指数位$E$：占$11$位，对应$b_{62}b_{61}\ldots b_{52}$
- 分数位$N$：占$52$位，对应$b_{51}b_{50}\ldots b_{0}$。



## 3.4 字符编码

为了表示字符，我们需要建立一套“字符集”，规定每个字符和二进制数之间的一一对应关系。

### 3.4.1 ASCII字符集

ASCII码是最早出现的字符集，其全称为American Standard Code for Information Interchange（美国标准信息交换代码）。

ASCII码字节的低7位表示一个字符，可以表示128个不同字符，但仅能够表示英文。

EASCII 字符集适用于不同地区，前128个字符统一为ASCII码，后128个字符定义不同以适应不同语言的需求。

### 3.4.2 GBK 字符集

GB2312字符集基本满足了汉字的计算机处理需要。

GBK字符集是在GB2312的基础上扩展得到的。在GBK的编码方案中，ASCII字符使用一个字节表示，汉字使用两个字节表示。

### 3.4.3 Unicode 字符集

Unicode的中文名称为“统一码”，致力于将全球范围内的字符纳入统一的字符集之中。

Unicode本质上是给每个字符分配唯一的“码点”（字符编号），其取值范围为U+0000至U+10FFFF。

Unicode并没有规定在计算机中如何存储这些字符码点。

一种直接的解决方案是将所有字符存储为等长的编码。但因为用等长编码会浪费空间。

### 3.4.4 UTF-8编码方法

UTF-8是一种可变长度的编码，使用1到4字节来表示一个字符。

- 对于长度为$1$字节的字符，将最高位设置为$0$，其余比特为Unicode码点。ASCII字符在Unicode字符集中占据了前128个码点。UTF-8编码可以向下兼容ASCII码。
- 对于长度为$n$字节的字符（其中$n>1$），将首个字节的高$n$位都设置为$1$，第$n+1$位设置为$0$；从第二个字节开始，将每个字节的高$2$位都设置为$10$；其余所有位用于填充字符的Unicode码点。

例子：

| 字符 |      Unicode      |                      UTF-8 |
| :--: | :---------------: | -------------------------: |
|  H   | 00000000 01001000 |                   01001000 |
|  e   | 00000000 01100101 |                   01100101 |
|  l   | 00000000 01101100 |                   01101100 |
|  l   | 00000000 01101100 |                   01101100 |
|  o   | 00000000 01101111 |                   01101111 |
|  算  | 01111011 10010111 | 11100111 10101110 10010111 |
|  法  | 01101100 11010101 | 11100110 10110011 10010101 |

UTF-16编码：所有的ASCII字符和常用的非英文字符，都用2字节表示；少数字符需要用到4字节表示。

UTF-32编码：每个字符都使用 4 字节。

从存储空间占用的角度看，使用UTF-8表示英文字符非常高效，因为它仅需1字节；使用UTF-16编码某些非英文字符（例如中文）会更加高效，因为它仅需2字节，而UTF-8可能需要3字节。

### 3.4.5 编程语言的字符编码

大多数编程语言采用UTF-16或UTF-32这类等长编码字，具有随机访问、字符计数、字符串操作均很方便。





# 第4章 数组与链表

## 4.1 数组

**数组（array）**是一种线性数据结构，其将相同类型的元素存储在连续的内存空间中。

**索引（index）**是元素在数组中的位置。从0开始。索引本质上是内存地址的偏移量。

### 4.1.1 数组常规操作

#### （1）初始化数组

数组的两种初始化方式：无初始值、给定初始值。在未指定初始值的情况下，大多数编程语言会将数组元素初始化为$0$。初始化和手动删除堆上数组的代码如下（[array.cpp](01_code_cpp\04_chapter_array_and_linkedlist\array.cpp)）：

```c++
/* 初始化数组 */
// 存储在栈上
int arr[5];
int nums[5] = { 1, 3, 2, 5, 4 };
// 存储在堆上（需要手动释放空间）
int* arr1 = new int[5];
int* nums1 = new int[5] { 1, 3, 2, 5, 4 };
// 动态分配数组（需要手动释放空间）
int size = 5;
int* arr3 = new int[size];
int* nums3 = new int[size]{1, 3, 2, 5, 4};

/* 删除存储在堆上的数组 */
delete[] arr2;      // 删除数组
delete[] nums2; 
delete[] arr3;
delete[] nums3;
arr2 = nullptr;     // 可选：将指针设为空指针，避免悬空指针
nums2 = nullptr;
arr3 = nullptr;
nums3 = nullptr;;
```

#### （2）访问元素

数组元素被存储在连续的内存空间中，给定数组内存地址（首元素内存地址）和某个元素的索引可直接访问该元素。

索引本质上是内存地址的偏移量。数组中访问元素的时间复杂度为$O(1)$。示例代码如下（[array.cpp](01_code_cpp\04_chapter_array_and_linkedlist\array.cpp)）：

```c++
/* 随机访问元素 */
int randomAccess(int *nums, int size)
{
    // 在区间 [0, size) 中随机抽取一个数字
    int randomIndex = rand() % size;
    // 获取并返回随机元素
    int randomNum = nums[randomIndex];
    return randomNum;
}
```

#### （3）插入元素

数组中间插入一个元素，则需要将该元素之后的所有元素都向后移动一位，之后再把元素赋值给该索引。

数组的长度是固定的，因此插入一个元素必定会导致数组尾部元素“丢失”。通过数组扩展实现防止元素丢失。

示例代码如下（[array.cpp](01_code_cpp\04_chapter_array_and_linkedlist\array.cpp)）：

```c++
/* 在数组的索引 index 处插入元素 num */
void insert(int *nums, int size, int num, int index)
{
    // 把索引 index 以及之后的所有元素向后移动一位
    for (int i = size - 1; i > index; i--)
    {
        nums[i] = nums[i - 1];
    }
    // 将 num 赋给 index 处的元素
    nums[index] = num;
}
```

#### （4）扩容数组

数组的长度是不可变的。

通过重新建立一个更大的数组，然后把原数组元素依次复制到新数组实现。

时间复杂度为$O(n)$，示例代码如下（[array.cpp](01_code_cpp\04_chapter_array_and_linkedlist\array.cpp)）：

```c++
/* 扩展数组长度 */
int *extend(int *nums, int size, int enlarge)
{
    // 初始化一个扩展长度后的数组
    int *res = new int[size + enlarge];
    // 将原数组中的所有元素复制到新数组
    for (int i = 0; i < size; i++)
    {
        res[i] = nums[i];
    }
    // 释放内存
    delete[] nums;
    // 返回扩展后的新数组
    return res;
}
```

#### （5）删除元素

若想删除索引$i$处的元素，则需要把索引$i$之后的元素都向前移动一位。

原先末尾的元素变得“无意义”了，所以我们无须特意去修改它。

示例代码如下（[array.cpp](01_code_cpp\04_chapter_array_and_linkedlist\array.cpp)）：

```c++
/* 删除索引 index 处的元素 */
void remove(int *nums, int size, int index)
{
    // 把索引 index 之后的所有元素向前移动一位
    for (int i = index; i < size - 1; i++)
    {
        nums[i] = nums[i + 1];
    }
}
```

#### （6）遍历数组

既可以通过索引遍历数组，也可以直接遍历获取数组中的每个元素。示例代码如下（[array.cpp](01_code_cpp\04_chapter_array_and_linkedlist\array.cpp)）：

```c++
/* 遍历数组 */
int traverse(int *nums, int size)
{
    int count = 0;
    // 通过索引遍历数组
    for (int i = 0; i < size; i++)
    {
        count += nums[i];
    }
    return count;
}
```

#### （7）查找元素

在数组中查找指定元素需要遍历数组，每轮判断元素值是否匹配，若匹配则输出对应索引。

因为数组是线性数据结构，所以上述查找操作被称为**“线性查找”**。

示例代码如下（[array.cpp](01_code_cpp\04_chapter_array_and_linkedlist\array.cpp)）：

```c++
/* 在数组中查找指定元素 */
int find(int *nums, int size, int target)
{
    for (int i = 0; i < size; i++)
    {
        if (nums[i] == target)
            return i;
    }
    return -1;
}
```

（8）测试代码

示例代码如下（[array.cpp](01_code_cpp\04_chapter_array_and_linkedlist\array.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
using namespace std;

/* 打印数组 */
template <typename T>
void printArray(T *arr, int n)
{
    cout << "[";
    for (int i = 0; i < n - 1; i++)
    {
        cout << arr[i] << ", ";
    }
    if (n >= 1)
        cout << arr[n - 1] << "]" << endl;
    else
        cout << "]" << endl;
}

/* Driver Code */
int main(void)
{
#ifdef __WIN32
    // Set the console output code page to UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleOutputCP(165001);
#endif
    /* 初始化数组 */
    initArray();
    int size = 5;
    int *nums = new int[size]{1, 2, 3, 4, 5};
    cout << "在 nums 中所有元素：";
    printArray(nums, size);

    /* 随机访问 */
    int randomNum = randomAccess(nums, size);
    cout << "在 nums 中获取随机元素：" << randomNum << endl;

    /* 插入元素 */
    insert(nums, size, 6, 2); // 在索引 2 处插入元素 6，最后一个元素 5 “丢失”
    cout << "在 nums 中索引 2 处插入元素 6 后，所有元素：";
    printArray(nums, size);

    /* 长度扩展 */
    int enlarge = 1;
    nums = extend(nums, size, enlarge);
    size += enlarge;
    cout << "在 nums 中扩展长度后，所有元素：";
    printArray(nums, size);

    /* 插入元素 */
    insert(nums, size, 7, 0); // 在索引 0 处插入元素 7，最后一个元素 5 “丢失”
    cout << "在 nums 中索引 0 处插入元素 7 后，所有元素：";
    printArray(nums, size);

    /* 删除元素 */
    remove(nums, size, 1); // 删除索引 1 处的元素，最后元素重复为 4
    cout << "在 nums 中删除索引 1 处的元素后，所有元素：";
    printArray(nums, size);

    /* 遍历数组 */
    cout << "通过索引遍历所有元素的和：" << traverse(nums, size) << endl;

    /* 查找元素 */
    int index = find(nums, size, 3);
    cout << "在 nums 中查找元素 3 ，得到索引 = " << index << endl;

    // 释放内存
    delete[] nums;

    return 0;
}
```

### 4.1.2 数组的优点与局限性

优点，连续内存带来的好处：

- 空间效率高
- 支持随机访问：时间复杂度为$O(1)$。
- 缓存局部性

局限性：

- **插入与删除效率低**：需要移动大量的元素，时间复杂度为$O(n)$。
- **长度不可变**：初始化后长度就固定。扩容数组需要复制原数组内容，开销很大。

- **插入可能丢失元素**：数组的长度不可变。在插入元素后，超出数组长度范围的元素会丢失。
- **空间浪费**：数组分配的大小超过实际所需，剩余空间浪费。

### 4.1.3 数组典型应用

- 随机访问：根据索引实现随机抽样一些样本。
- 排序和搜索：快速排序、归并排序、二分查找等都主要在数组上进行。
- 查找表：快速查找一个元素或其对应关系时，可以使用数组作为查找表。
- 机器学习：向量、矩阵、张量之间的线性代数运算以数组的形式构建的。
- 数据结构实现：实现栈、队列、哈希表、堆、图等数据结构。

### 4.1.4 堆与栈上的数组

无论是存储在堆或栈上的数组，均是连续存储，数据操作效率基本一致。

- 栈的空间小于堆
- 栈由编译器自动完成分配；堆代码中动态分配，更容易碎片化。堆上的分配和释放操作通常比栈上的慢。
- 堆上数组大小更灵活，可以代码运行时确定；栈上数组大小编译时已确定。



## 4.2 链表

**链表（linked list）**是一种线性数据结构，其中的每个元素都是一个节点对象，各个节点通过“引用”相连接。

链表的组成单位是**节点（node）**对象。每个节点都包含两项数据：节点的“值”和指向下一节点的“引用”。

- 链表的首个节点被称为“头节点”，最后一个节点被称为“尾节点”。
- 尾节点指向的是“空”。
- 在 C、C++ 等支持指针的语言中引用”应被替换为“指针”。

链表节点`ListNode`除了包含值，还需额外保存一个引用（指针）。因此在相同数据量下，**链表比数组占用更多的内存空间**。链表节点的定义代码（[linked_list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\linked_list.cpp)）：

```c++
/* 链表节点结构体 */
struct ListNode 
{
    int val;         // 节点值
    ListNode *next;  // 指向下一节点的指针
    ListNode(int x) : val(x), next(nullptr) {}  // 构造函数
};
```

### 4.2.1 链表常用操作

#### （1）初始化链表

初始化链表的两个步骤：

- 初始化节点
- 构建节点之间的引用关系

我们通常将头节点当作链表的代称。

示例代码如下（[linked_list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\linked_list.cpp)）：

```c++
/* 初始化链表 */
ListNode *initLinkedList(void)
{
    // 初始化各个节点
    ListNode *n0 = new ListNode(1);
    ListNode *n1 = new ListNode(3);
    ListNode *n2 = new ListNode(2);
    ListNode *n3 = new ListNode(5);
    ListNode *n4 = new ListNode(4);
    // 构建节点之间的引用
    n0->next = n1;
    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    return n0;
}
```

#### （2）插入节点

插入节点只需改变两个节点引用（指针）即可，时间复杂度为$O(1)$。示例代码如下（[linked_list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\linked_list.cpp)）：

```c++
/* 在链表的节点 n0 之后插入节点 P */
void insert(ListNode *n0, ListNode *P)
{
    ListNode *n1 = n0->next;    // 保存 n0 的下一个节点 n1
    P->next = n1;               // 将 P 的 next 指向 n1
    n0->next = P;               // 将 n0 的 next 指向 P，完成插入
}
```

#### （3）删除节点

只需改变一个节点的引用（指针）即可。示例代码如下（[linked_list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\linked_list.cpp)）：

```c++
/* 删除链表的节点 n0 之后的首个节点 */
void remove(ListNode *n0)
{
    if (n0->next == nullptr)    // 尾节点没有下一个节点，无法删除
        return;
    // n0 -> P -> n1
    ListNode *P = n0->next;     // 保存 n0 的下一个节点 P 的引用
    ListNode *n1 = P->next;     // 保存 P 的下一个节点 n1 的引用
    n0->next = n1;              // 将 n0 的 next 指向 n1，完成删除  
    // 释放内存
    delete P;                   // 删除节点 P，释放内存 
}
```

#### （4）访问节点

在链表中访问节点的效率较低，需要从头节点出发，逐个向后遍历，直至找到目标节点。时间复杂度为$O(n)$。示例代码如下（[linked_list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\linked_list.cpp)）：

```c++
/* 访问链表中索引为 index 的节点 */
ListNode *access(ListNode *head, int index)
{
    for (int i = 0; i < index; i++)
    {
        if (head == nullptr)
            return nullptr;
        head = head->next;
    }
    return head;
}
```

#### （5）查找节点

遍历链表，查找其中值为`target`的节点。此过程也属于线性查找。示例代码如下（[linked_list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\linked_list.cpp)）：

```c++
/* 在链表中查找值为 target 的首个节点 */
int find(ListNode *head, int target)
{
    int index = 0;
    while (head != nullptr)
    {
        if (head->val == target)
            return index;
        head = head->next;
        index++;
    }
    return -1;
}
```

#### （6）测试代码

示例代码如下（[linked_list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\linked_list.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

/* 链表节点结构体 */
struct ListNode
{
    int val;                                   // 节点值
    ListNode *next;                            // 指向下一节点的指针
    ListNode(int x) : val(x), next(nullptr) {} // 构造函数
};

/* 打印链表 */
void printLinkedList(ListNode *head)
{
    bool firstNode = true;
    while (head != nullptr)
    {
        if (!firstNode)
        {
            cout << " -> ";
        }
        else
        {
            firstNode = false;
        }
        cout << head->val;
        head = head->next;
    }
    cout << endl;
}

// ... 其他函数 ....

int main(void)
{
#ifdef _WIN32
    // Set the console output code page to UTF-8
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化链表 */
    ListNode *n0 = initLinkedList();
    cout << "初始化的链表为" << endl;
    printLinkedList(n0);

    /* 插入节点 */
    insert(n0, new ListNode(0));
    cout << "插入节点后的链表为" << endl;
    printLinkedList(n0);

    /* 删除节点 */
    remove(n0->next);
    cout << "删除节点后的链表为" << endl;
    printLinkedList(n0);

    /* 访问节点 */
    int index = 3;
    ListNode *node = access(n0, index);
    if (node != nullptr)
        cout << "访问索引 " << index << " 处的节点值为：" << node->val << endl;
    else
        cout << "访问索引 " << index << " 处的节点不存在。" << endl;

    /* 查找节点 */
    int target = 5;
    index = find(n0, target);
    if (index != -1)
        cout << "查找值为 " << target << " 的节点，其索引为：" << index << endl;
    else
        cout << "未找到值为 " << target << " 的节点。" << endl;

    /* 释放内存 */
    ListNode *pre;
    ListNode *cur = n0;
    while (cur != nullptr) {
        pre = cur;
        cur = cur->next;
        delete pre;
    }
    return 0;
}
```

### 4.2.2 常见链表类型

- 单向链表：前面介绍的普通链表。前一个节点指向后一个节点。首个节点叫头节点，最后一个节点叫尾节点。尾节点指向空。
- 环形链表：令单向链表的尾节点指向头节点（首尾相接）。
- 双向链表：双向链表的节点定义同时包含指向后继节点（下一个节点）和前驱节点（上一个节点）的引用（指针）。

```c++
/* 双向链表节点结构体 */
struct ListNode {
    int val;         // 节点值
    ListNode *next;  // 指向后继节点的指针
    ListNode *prev;  // 指向前驱节点的指针
    ListNode(int x) : val(x), next(nullptr), prev(nullptr) {}  // 构造函数
};
```

### 4.2.3 链表典型应用

单向链表通常用于实现栈、队列、哈希表和图等数据结构。

双向链表常用于需要快速查找前一个和后一个元素的场景。

- 高级数据结构
- 浏览器历史
- LRU 算法

环形链表常用于需要周期性操作的场景。时间片轮转调度算法、数据缓冲区。



## 4.3 数组 vs. 链表

数组与链表的效率对比：

|              | 数组                           | 链表           |
| :----------- | :----------------------------- | :------------- |
| **存储方式** | 连续内存空间                   | 分散内存空间   |
| **容量扩展** | 长度不可变                     | 可灵活扩展     |
| **内存效率** | 元素占用内存少、但可能浪费空间 | 元素占用内存多 |
| **访问元素** | $O(1)$                         | $O(n)$         |
| **添加元素** | $O(n)$                         | $O(1)$         |
| **删除元素** | $O(n)$                         | $O(1)$         |



## 4.4 列表

**列表（list）**是一个抽象的数据结构概念，它表示元素的有序集合，支持元素访问、修改、添加、删除和遍历等操作，无须使用者考虑容量限制的问题。列表可以基于链表或数组实现。

- 链表天然可以看作一个列表。
- 数组只能看作一个具有长度限制的列表。

当使用数组实现列表时，**长度不可变的性质会导致列表的实用性降低**。

我们可以使用**动态数组（dynamic array）**来实现列表，解决数组长度受限的问题。

**许多编程语言中的标准库提供的列表是基于动态数组实现的**。

### 4.4.1 列表常用操作

示例代码如下（[list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\list.cpp)）:

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

void printVector(const vector<int> &nums)
{
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i];
        if (i != nums.size() - 1)
            cout << ", ";
    }
    cout << "]" << endl;
}

int main(void)
{
#ifdef _WIN32
    // Set the console output code page to UTF-8
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化列表 */
    // 无初始值无初始值初始化
    vector<int> numsUninit;
    // 有初始值初始化
    vector<int> nums = {1, 3, 2, 5, 4};
    cout << "列表 numsUninit = ";
    printVector(numsUninit);
    cout << "列表 nums = ";
    printVector(nums);

    /* 访问元素，时间复杂度为 O(1) */
    int num = nums[1];
    cout << "访问索引 1 处的元素，得到 num = " << num << endl;

    /* 更新元素，时间复杂度为 O(1)*/
    nums[1] = 0;
    cout << "将索引 1 处的元素更新为 0 ，得到 nums = ";
    printVector(nums);

    /* 清空列表，时间复杂度为 O(n) */
    nums.clear();
    cout << "清空列表后 nums = ";
    printVector(nums);

    /* 在尾部添加元素，时间复杂度为 O(1)，容量足够，未扩容 */
    nums.push_back(1);
    nums.push_back(3);
    nums.push_back(2);
    nums.push_back(5);
    nums.push_back(4);
    cout << "添加元素后 nums = ";
    printVector(nums);

    /* 在中间插入元素，时间复杂度为 O(n) */
    nums.insert(nums.begin() + 3, 6);
    cout << "在索引 3 处插入数字 6 ，得到 nums = ";
    printVector(nums);

    /* 删除元素，时间复杂度为 O(n) */
    nums.erase(nums.begin() + 3);
    cout << "删除索引 3 处的元素，得到 nums = ";
    printVector(nums);

    /* 通过索引遍历列表，时间复杂度为 O(n) */
    int count = 0;
    for (int i = 0; i < nums.size(); i++)
    {
        count += nums[i];
    }
    /* 直接遍历列表元素，时间复杂度为 O(n)*/
    count = 0;
    for (int x : nums)
    {
        count += x;
    }

    /* 拼接两个列表 */
    vector<int> nums1 = {6, 8, 7, 10, 9};
    nums.insert(nums.end(), nums1.begin(), nums1.end());
    cout << "将列表 nums1 拼接到 nums 之后，得到 nums = ";
    printVector(nums);

    /* 排序列表 */
    sort(nums.begin(), nums.end());
    cout << "排序列表后 nums = ";
    printVector(nums);

    return 0;
}
```

### 4.4.2 列表实现

简易版列表，包括以下三个重点设计。

- 初始容量
- 数量记录
- 扩容机制

示例代码如下（[my_list.cpp](01_code_cpp\04_chapter_array_and_linkedlist\my_list.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 列表类 */
class MyList {
  private:
    int *arr;               // 数组（存储列表元素）
    int arrCapacity = 10;   // 列表容量
    int arrSize = 0;        // 列表长度（当前元素数量）
    int extendRatio = 2;    // 每次列表扩容的倍数

  public:
    /* 构造方法 */
    MyList() {
        arr = new int[arrCapacity];
    }

    /* 析构方法 */
    ~MyList() {
        delete[] arr;
    }

    /* 获取列表长度（当前元素数量）*/
    int size() {
        return arrSize;
    }

    /* 获取列表容量 */
    int capacity() {
        return arrCapacity;
    }

    /* 访问元素 */
    int get(int index) {
        // 索引如果越界，则抛出异常，下同
        if (index < 0 || index >= size())
            throw out_of_range("索引越界");
        return arr[index];
    }

    /* 更新元素 */
    void set(int index, int num) {
        if (index < 0 || index >= size())
            throw out_of_range("索引越界");
        arr[index] = num;
    }

    /* 在尾部添加元素 */
    void add(int num) {
        // 元素数量超出容量时，触发扩容机制
        if (size() == capacity())
            extendCapacity();
        arr[size()] = num;
        // 更新元素数量
        arrSize++;
    }

    /* 在中间插入元素 */
    void insert(int index, int num) {
        if (index < 0 || index >= size())
            throw out_of_range("索引越界");
        // 元素数量超出容量时，触发扩容机制
        if (size() == capacity())
            extendCapacity();
        // 将索引 index 以及之后的元素都向后移动一位
        for (int j = size() - 1; j >= index; j--) {
            arr[j + 1] = arr[j];
        }
        arr[index] = num;
        // 更新元素数量
        arrSize++;
    }

    /* 删除元素 */
    int remove(int index) {
        if (index < 0 || index >= size())
            throw out_of_range("索引越界");
        int num = arr[index];
        // 将索引 index 之后的元素都向前移动一位
        for (int j = index; j < size() - 1; j++) {
            arr[j] = arr[j + 1];
        }
        // 更新元素数量
        arrSize--;
        // 返回被删除的元素
        return num;
    }

    /* 列表扩容 */
    void extendCapacity() {
        // 新建一个长度为原数组 extendRatio 倍的新数组
        int newCapacity = capacity() * extendRatio;
        int *tmp = arr;
        arr = new int[newCapacity];
        // 将原数组中的所有元素复制到新数组
        for (int i = 0; i < size(); i++) {
            arr[i] = tmp[i];
        }
        // 释放内存
        delete[] tmp;
        arrCapacity = newCapacity;
    }

    /* 将列表转换为 Vector 用于打印 */
    vector<int> toVector() {
        // 仅转换有效长度范围内的列表元素
        vector<int> vec(size());
        for (int i = 0; i < size(); i++) {
            vec[i] = arr[i];
        }
        return vec;
    }
};

void printVector(const vector<int> &nums)
{
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i];
        if (i != nums.size() - 1)
            cout << ", ";
    }
    cout << "]" << endl;
}

int main(void)
{  
#ifdef _WIN32
    // Set the console output code page to UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);    
#endif

/* 初始化列表 */
    MyList *nums = new MyList();
    /* 在尾部添加元素 */
    nums->add(1);
    nums->add(3);
    nums->add(2);
    nums->add(5);
    nums->add(4);
    cout << "列表 nums = ";
    vector<int> vec = nums->toVector();
    printVector(vec);
    cout << "容量 = " << nums->capacity() << " ，长度 = " << nums->size() << endl;

    /* 在中间插入元素 */
    nums->insert(3, 6);
    cout << "在索引 3 处插入数字 6 ，得到 nums = ";
    vec = nums->toVector();
    printVector(vec);

    /* 删除元素 */
    nums->remove(3);
    cout << "删除索引 3 处的元素，得到 nums = ";
    vec = nums->toVector();
    printVector(vec);

    /* 访问元素 */
    int num = nums->get(1);
    cout << "访问索引 1 处的元素，得到 num = " << num << endl;

    /* 更新元素 */
    nums->set(1, 0);
    cout << "将索引 1 处的元素更新为 0 ，得到 nums = ";
    vec = nums->toVector();
    printVector(vec);

    /* 测试扩容机制 */
    for (int i = 0; i < 10; i++) {
        // 在 i = 5 时，列表长度将超出列表容量，此时触发扩容机制
        nums->add(i);
    }
    cout << "扩容后的列表 nums = ";
    vec = nums->toVector();
    printVector(vec);
    cout << "容量 = " << nums->capacity() << " ，长度 = " << nums->size() << endl;

    // 释放内存
    delete nums;

    return 0;
}
```



## 4.5 内存与缓存

数组和链表分别代表了“连续存储”和“分散存储”两种物理结构。物理结构在很大程度上决定了程序对内存和缓存的使用效率。

### 4.5.1 计算机存储设备

计算机中包括三种类型的存储设备：**硬盘（hard disk）**、**内存（random-access memory, RAM）**、**缓存（cache memory）**。

硬盘用于长期存储大量数据，内存用于临时存储程序运行中正在处理的数据，而缓存则用于存储经常访问的数据和指令，以提高程序运行效率。

在程序运行时，数据会从硬盘中被读取到内存中，供CPU计算使用。缓存可以看作CPU的一部分，它通过智能地从内存加载数据，从而显著提升程序的执行效率。

### 4.5.2 数据结构的内存效率

内存是有限的，且同一块内存不能被多个程序共享，我们希望数据结构能够尽可能高效地利用空间。

- 数组
  - 连续存储，不需要额外引用（指针）空间，利用率高。
  - 需要一次性分配足够的连续内存空间，这可能导致内存浪费。
  - 扩容需要额外的时间和空间成本。
- 链表：以“节点”为单位动态内存分配和回收，提供了更大的灵活性。

在程序运行时，随着反复申请与释放内存，空闲内存的碎片化程度会越来越高。

- 数组：连续存储，相对不容易导致内存碎片化。
- 链表：分散存储的，在频繁的插入与删除操作中，更容易导致内存碎片化。

### 4.5.3 数据结构的缓存效率

缓存速度快，容量小。

当CPU尝试访问的数据不在缓存中时，就会发生**缓存未命中（cache miss）**，此时CPU不得不从速度较慢的内存中加载所需数据。

缓存未命中”越少，CPU 读写数据的效率就越高。

**缓存命中率（cache hit rate）**是CPU 从缓存中成功获取数据的比例。

缓存采取的数据加载机制：

- 缓存行：多字节加载
- 预取机制：尝试预测数据访问模式，提前加载。
- 空间局部性：如果一个数据被访问，那么它附近的数据可能近期也会被访问。加载某一数据时，也会加载其附近的数据。
- 时间局部性：如果一个数据被访问，那么它在不久的将来很可能再次被访问。缓存就是利用了这一个原理。

数组具有更高的缓存命中率，因此它在操作效率上通常优于链表。

高缓存效率并不意味着数组在所有情况下都优于链表。

## 4.6 std::list vs. std::vector

C++ STL 里面的`std::list` 已经实现了双向链表，但好像一些算法书上不怎么直接使用它，是不是因为有什么局限性呢？

一方面，我们往往更青睐使用数组实现算法，而只在必要时才使用链表，主要有两个原因。

- 空间开销：由于每个元素需要两个额外的指针（一个用于前一个元素，一个用于后一个元素），所以`std::list`通常比`std::vector`更占用空间。
- 缓存不友好：由于数据不是连续存放的，因此`std::list`对缓存的利用率较低。一般情况下，`std::vector` 的性能会更好。

另一方面，必要使用链表的情况主要是二叉树和图。栈和队列往往会使用编程语言提供的 `stack` 和 `queue` ，而非链表。





# 第5章 栈与队列

## 5.1 栈

**栈（stack）**是一种遵循先入后出逻辑的线性数据结构，可以类比为桌面上的一摞盘子。

- “栈顶”：堆叠元素的顶部。
- “栈底”：堆叠元素的底部。
- “入栈”：把元素添加到栈顶的操作。
- “出栈”：删除栈顶元素的操作。

### 5.1.1 栈的常用操作

 栈的操作与效率：

| 方法   | 描述                   | 时间复杂度 |
| :----- | :--------------------- | :--------- |
| push() | 元素入栈（添加至栈顶） | $O(1)$     |
| pop()  | 栈顶元素出栈           | $O(1)$     |
| peek() | 访问栈顶元素           | $O(1)$     |

C++内置的栈类使用代码如下（[stack.cpp](01_code_cpp\05_chapter_stack_and_queue\stack.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <stack>
using namespace std;

void printStack(stack<int> stack)
{
    bool firstElement = true;
    cout << "栈顶[";
    while (!stack.empty())
    {
        if(firstElement) {
            firstElement = false;
        }
        else {
            cout << ", ";
        }
        cout << stack.top();
        stack.pop();
    }
    cout << "]栈底" << endl;
}

int main(void)
{
#ifdef _WIN32
    // Set the console output code page to UTF-8    
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 初始化栈 */
    stack<int> stack;

    /* 元素入栈 */
    stack.push(1);
    stack.push(3);
    stack.push(2);
    stack.push(5);
    stack.push(4);
    cout << "栈 stack = ";
    printStack(stack);

    /* 访问栈顶元素 */
    int top = stack.top();
    cout << "栈顶元素 top = " << top << endl;

    /* 元素出栈 */
    stack.pop(); // 无返回值
    cout << "出栈元素 pop = " << top << "，出栈后 stack = ";
    printStack(stack);

    /* 获取栈的长度 */
    int size = stack.size();
    cout << "栈的长度 size = " << size << endl;

    /* 判断是否为空 */
    bool empty = stack.empty();
    cout << "栈是否为空 = " << empty << endl;

    return 0;
}
```

### 5.1.2 基于链表的栈实现

“头插法”：

- 将链表的头节点视为栈顶，尾节点视为栈底。
- 入栈操作只需将元素插入链表头部。
- 出栈操作只需将头节点从链表中删除。

基于链表实现栈的示例代码（[linkedlist_stack.cpp](01_code_cpp\05_chapter_stack_and_queue\linkedlist_stack.cpp)）如下：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int value;
    ListNode *next;
    ListNode(int x) : value(x), next(nullptr) {}
};

/* 基于链表实现的栈 */
class LinkedListStack
{
private:
    ListNode *stackTop; // 将头节点作为栈顶
    int stackSize;      // 栈的长度

public:
    LinkedListStack() : stackTop(nullptr), stackSize(0) {}

    ~LinkedListStack()
    {
        ListNode *temp; // 临时指针用于遍历链表
        // 遍历链表并释放所有节点的内存
        while (stackTop != nullptr)
        {
            temp = stackTop;           // 临时指针指向当前栈顶
            stackTop = stackTop->next; // 更新栈顶为下一个节点
            delete temp;               // 释放原栈顶节点的内存
        }
    }

    /* 元素入栈 */
    void push(int value)
    {
        ListNode *newNode = new ListNode(value);
        newNode->next = stackTop; // 将新节点的 next 指向当前栈顶
        stackTop = newNode;       // 更新栈顶为新节点
        stackSize++;              // 栈的长度加 1
    }

    /* 元素出栈 */
    int pop()
    {
        int value = top();         // 获取当前栈顶元素的值
        ListNode *temp = stackTop; // 临时指针指向当前栈顶
        stackTop = stackTop->next; // 更新栈顶为下一个节点
        delete temp;               // 释放原栈顶节点的内存
        stackSize--;               // 栈的长度减 1
        return value;
    }

    /* 访问栈顶元素 */
    int top()
    {
        if (isEmpty())
            throw out_of_range("栈为空");
        return stackTop->value; // 返回当前栈顶元素的值
    }

    /* 获取栈的长度 */
    int size()
    {
        return stackSize; // 返回当前栈的长度
    }

    /* 判断是否为空 */
    bool isEmpty()
    {
        return stackSize == 0; // 当栈的长度为 0 时，返回 true，否则返回 false
    }

    /* 将 List 转化为 Array 并返回 */
    vector<int> toArray()
    {
        vector<int> res(size());            // 创建一个大小为栈长度的 vector 数组
        ListNode *current = stackTop;
        for (int i = 0; i < stackSize; i++)
        {
            res[i] = current->value;
            current = current->next;
        }
        return res;
    }

};

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "栈顶[";
    for (const auto &value : vec)
    {
        if(firstElement) {
            firstElement = false;
        }
        else {
            cout << ", ";
        }
        cout << value;
    }
    cout << "]栈底" << endl;
}

/* Driver Code */
int main(void)
{
#ifdef _WIN32
    // Set the console output code page to UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 初始化栈 */
    LinkedListStack stack;

    /* 元素入栈 */
    stack.push(1);
    stack.push(3);
    stack.push(2);
    stack.push(5);
    stack.push(4);
    cout << "栈 stack = ";
    printVector(stack.toArray());

    /* 访问栈顶元素 */
    int top = stack.top();
    cout << "栈顶元素 top = " << top << endl;

    /* 元素出栈 */
    int pop = stack.pop();
    cout << "出栈元素 pop = " << pop << "，出栈后 stack = ";
    printVector(stack.toArray());

    /* 获取栈的长度 */
    int size = stack.size();
    cout << "栈的长度 size = " << size << endl;
    
    /* 判断是否为空 */
    bool empty = stack.isEmpty();
    cout << "栈是否为空 = " << empty << endl;

    return 0;
}
```

### 5.1.3 基于数组的栈实现

将数组的尾部作为栈顶，入栈与出栈操作分别对应在数组尾部添加元素与删除元素，时间复杂度都为$O(1)$。

使用动态数组，无须自行处理数组扩容问题。示例代码（[linkedlist_stack.cpp](01_code_cpp\05_chapter_stack_and_queue\linkedlist_stack.cpp)）如下：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 基于数组实现的栈 */
class ArrayStack
{
private:
    vector<int> stack; // 使用 vector 来存储栈中的元素
public:
    /* 获取栈的长度 */
    int size()
    {
        return stack.size();
    }

    /* 判断栈是否为空 */
    bool isEmpty()
    {
        return stack.size() == 0;
    }
    /* 元素入栈 */
    void push(int value)
    {
        stack.push_back(value); // 将元素添加到 vector 的末尾
    }
    /* 元素出栈 */
    int pop()
    {
        int num = top();
        stack.pop_back();
        return num;
    }
    /* 访问栈顶元素 */
    int top()
    {
        if (isEmpty())
            throw out_of_range("栈为空");
        return stack.back();
    }
    /* 返回 Vector */
    vector<int> toVector()
    {
        return stack;
    }
};

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "栈顶[";
    for (const auto &value : vec)
    {
        if (firstElement)
        {
            firstElement = false;
        }
        else
        {
            cout << ", ";
        }
        cout << value;
    }
    cout << "]栈底" << endl;
}

int main(void)
{
#ifdef _WIN32
    // Set the console output code page to UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 初始化栈 */
    ArrayStack stack;

    /* 元素入栈 */
    stack.push(1);
    stack.push(2);
    stack.push(3);
    cout << "栈 stack = ";
    printVector(stack.toVector());

    /* 访问栈顶元素 */
    cout << "栈顶元素 =" << stack.top() << endl; // 输出 3

    /* 元素出栈 */
    cout << "出栈元素 pop =" << stack.pop() << "，出栈后 stack = ";
    printVector(stack.toVector());

    /* 获取栈的长度 */
    cout << "栈的长度 size = " << stack.size() << endl;

    /* 判断是否为空 */
    cout << "栈是否为空 = " << (stack.isEmpty() ? "是" : "否") << endl; // 输出 否

    return 0;
}

```

### 5.1.4 两种实现对比

支持操作：数组实现额外支持随机访问，但超出栈的定义范畴，一般不会用到。

时间效率：

- 基于数组的实现具有很好的缓存本地性，但超出容量会触发扩容，时间复杂度为$O(n)$，平均效率更高。
- 基于链表的实现不存在扩容问题，提供更加稳定的效率表现。

空间效率：

- 基于数组实现的栈有初始大小，可能造成一定的空间浪费。
- 链表节点需要额外存储指针，占用的空间相对较大。

### 5.1.5 栈的典型应用

- 浏览器中的后退与前进、软件中的撤销与反撤销。
- 程序内存管理。



## 5.2 队列

**队列（queue）**是一种遵循先入先出规则的线性数据结构，模拟了排队现象。

- “队首”：队列头部。
- “队尾”：队列尾部。
- “入队”：将把元素加入队尾的操作。
- “出队”：删除队首元素的操作。

### 5.2.1 队列常用操作

队列操作与效率：

| 方法名 | 描述                         | 时间复杂度 |
| :----- | :--------------------------- | :--------- |
| push() | 元素入队，即将元素添加至队尾 | $O(1)$     |
| pop()  | 队首元素出队                 | $O(1)$     |
| peek() | 访问队首元素                 | $O(1)$     |

C++现成的队列类，代码如下（[queue.cpp](01_code_cpp\05_chapter_stack_and_queue\queue.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <queue>
using namespace std;

void printQueue(queue<int> q) {
    cout << "队头[";
    while (!q.empty()) {
        cout << q.front();
        q.pop();
        if (!q.empty()) {
            cout << ", ";
        }
    }
    cout << "]队尾" << endl;
}

/* Driver Code */
int main(void)
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 创建一个队列 */
    queue<int> queue;

    /* 元素入队 */
    queue.push(1);
    queue.push(3);
    queue.push(2);
    queue.push(5);
    queue.push(4);
    cout << "队列 queue = ";
    printQueue(queue);

    /* 访问队首元素 */
    int front = queue.front();
    cout << "队首元素 front = " << front << endl;

    /* 元素出队 */
    queue.pop();
    /* 元素出队 */
    queue.pop();
    cout << "出队元素 front = " << front << "，出队后 queue = ";
    printQueue(queue);

    /* 获取队列的长度 */
    cout << "队列长度 size = " << queue.size() << endl;

    /* 判断队列是否为空 */
    cout << "队列是否为空 empty = " << (queue.empty() ? "是" : "否") << endl;
    return 0;
}

```

### 5.2.2 基于链表的队列实现

将链表的“头节点”和“尾节点”分别视为“队首”和“队尾”，规定队尾仅可添加节点，队首仅可删除节点。

以下是用链表实现队列以及测试的代码（[linkedlist_queue.cpp](01_code_cpp\05_chapter_stack_and_queue\linkedlist_queue.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 基于链表的队列实现 */
class LinkedListQueue
{
private:
    ListNode *front; // 列表头节点作为队头指针
    ListNode *rear;  // 列表尾节点作为队尾指针
    int queueSize;   // 队列的长度

public:
    LinkedListQueue() : front(nullptr), rear(nullptr), queueSize(0) {} // 构造函数，初始化队列为空
    ~LinkedListQueue()                                                 // 析构函数，释放队列中的所有节点
    {
        while (front != nullptr)
        {
            ListNode *temp = front;
            front = front->next;
            delete temp;
        }
    }

    /* 获取队列的长度 */
    int size() const
    {
        return queueSize;
    }

    /* 判断队列是否为空 */
    bool isEmpty() const
    {
        return queueSize == 0;
    }

    /* 元素入队 */
    void push(int value)
    {
        ListNode *newNode = new ListNode(value); // 创建一个新的节点
        // 如果队列为空，则令头、尾节点都指向该节点
        if (nullptr == front || nullptr == rear)
        {
            front = rear = newNode;
        }
        else // 如果队列不为空，则将该节点添加到尾节点后
        {
            rear->next = newNode; // 将新节点链接到队尾
            rear = newNode;       // 更新 rear 指针
        }
        queueSize++; // 增加队列长度
    }

    /* 出队 */
    int pop()
    {
        int num = peek();
        // 删除头节点
        ListNode *tmp = front;
        front = front->next;
        // 释放内存
        delete tmp;
        queueSize--;
        return num;
    }

    /* 访问队首元素 */
    int peek()
    {
        if (size() == 0)
            throw out_of_range("队列为空");
        return front->value;
    }

    /* 将链表转化为 Vector 并返回 */
    vector<int> toVector()
    {
        ListNode *node = front;
        vector<int> res(size());
        for (int i = 0; i < res.size(); i++)
        {
            res[i] = node->value;
            node = node->next;
        }
        return res;
    }
};

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "队首[";
    for (const auto &value : vec)
    {
        if (firstElement)
        {
            firstElement = false;
        }
        else
        {
            cout << ", ";
        }
        cout << value;
    }
    cout << "]队尾" << endl;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化队列 */
    LinkedListQueue queue;
    /* 元素入队 */
    queue.push(1);
    queue.push(3);
    queue.push(2);
    queue.push(5);
    queue.push(4);
    cout << "队列 queue = ";
    printVector(queue.toVector());

    /* 访问队首元素 */
    int peek = queue.peek();
    cout << "队首元素 = " << peek << endl;

    /* 元素出队 */
    peek = queue.pop();
    cout << "出队元素 pop = " << peek << "，出队后 queue = ";
    printVector(queue.toVector());

    /* 获取队列的长度 */
    cout << "队列长度 size = " << queue.size() << endl;

    /* 判断队列是否为空 */
    cout << "队列是否为空 empty = " << (queue.isEmpty() ? "是" : "否") << endl;

    return 0;
}

```

### 5.2.3 基于数组的队列实现

将数组视为首尾相接的“环形数组”。使用一个变量`front`指向队首元素的索引，一个变量`size`用于记录队列长度，使用`rear = front + size`计算`rear`指向队尾。

- **数组中包含元素的有效区间为`[front, rear - 1]`**
- 入队操作：将输入元素赋值给`rear`索引处，并将`size`增加 1 。
- 出队操作：只需将`front`增加 1 ，并将`size`减少 1 。

入队和出队操作只需进行一次操作，时间复杂度均为$O(n)$。示例代码如下（[array_queue.cpp](01_code_cpp\05_chapter_stack_and_queue\array_queue.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;
struct ListNode
{
    int value;      // 节点的值
    ListNode *next; // 指向下一个节点的指针

    ListNode(int val) : value(val), next(nullptr) {} // 构造函数，初始化节点值和指针
};

/* 基于数组的队列实现 */
class ArrayQueue
{
private:
    int *nums;       // 用于存储队列元素的数组
    int front;       // 队首指针，指向队首元素
    int queSize;     // 队列长度
    int queCapacity; // 队列容量
public:
    ArrayQueue(int capacity) : front(0), queSize(0), queCapacity(capacity)
    {
        nums = new int[capacity]; // 初始化数组，分配内存
    }

    ~ArrayQueue()
    {
        delete[] nums; // 释放数组内存
    }

    /* 元素入队 */
    void push(int value)
    {
        if (queSize == queCapacity)
            throw out_of_range("队列已满");
        int rear = (front + queSize) % queCapacity; // 计算队尾位置
        nums[rear] = value;                         // 将元素添加到队尾
        queSize++;                                  // 队列长度加 1
    }

    /* 元素出队 */
    int pop()
    {
        if (queSize == 0)
            throw out_of_range("队列为空");
        int num = nums[front];             // 获取队首元素的值
        front = (front + 1) % queCapacity; // 更新队首指针
        queSize--;                         // 队列长度减 1
        return num;
    }

    /* 访问队首元素 */
    int peek()
    {
        if (queSize == 0)
            throw out_of_range("队列为空");
        return nums[front]; // 返回当前队首元素的值
    }

    /* 获取队列容量 */
    int capacity()
    {
        return queCapacity; // 返回队列的容量
    }

    /* 获取队列的长度 */
    int size()
    {
        return queSize; // 返回当前队列的长度
    }

    /* 判断是否为空 */
    bool isEmpty()
    {
        return queSize == 0; // 当队列的长度为 0 时，返回 true，否则返回 false
    }

    /* 将数组转化为 Vector 并返回 */
    vector<int> toVector()
    {
        // 仅转换有效长度范围内的列表元素
        vector<int> arr(queSize);
        for (int i = 0, j = front; i < queSize; i++, j++)
        {
            arr[i] = nums[j % queCapacity];
        }
        return arr;
    }
};

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "队首[";
    for (const auto &value : vec)
    {
        if (firstElement)
        {
            firstElement = false;
        }
        else
        {
            cout << ", ";
        }
        cout << value;
    }
    cout << "]队尾" << endl;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化队列 */
    int capacity = 10;
    ArrayQueue *queue = new ArrayQueue(capacity);

    /* 元素入队 */
    queue->push(1);
    queue->push(3);
    queue->push(2);
    queue->push(5);
    queue->push(4);
    cout << "队列 queue = ";
    printVector(queue->toVector());

    /* 访问队首元素 */
    int peek = queue->peek();
    cout << "队首元素 peek = " << peek << endl;

    /* 元素出队 */
    peek = queue->pop();
    cout << "出队元素 pop = " << peek << "，出队后 queue = ";
    printVector(queue->toVector());

    /* 获取队列的长度 */
    int size = queue->size();
    cout << "队列长度 size = " << size << endl;

    /* 判断队列是否为空 */
    bool empty = queue->isEmpty();
    cout << "队列是否为空 = " << empty << endl;

    /* 测试环形数组 */
    for (int i = 0; i < 10; i++) {
        queue->push(i);
        queue->pop();
        cout << "第 " << i << " 轮入队 + 出队后 queue = ";
        printVector(queue->toVector());
    }

    // 释放内存
    delete queue;

    return 0;
}

```

### 5.2.4 队列典型应用

- 网购订单进入处理队列，依次处理。
- 各类待办事项，先来后到处理。



## 5.3 双向队列

在队列中，我们仅能删除头部元素或在尾部添加元素。

**双向队列（double-ended queue）**允许在头部和尾部执行元素的添加或删除操作。

### 5.3.1 双向队列常用操作

双向队列操作与效率：

| 方法名       | 描述             | 时间复杂度 |
| :----------- | :--------------- | :--------- |
| push_first() | 将元素添加至队首 | $O(1)$     |
| push_last()  | 将元素添加至队尾 | $O(1)$     |
| pop_first()  | 删除队首元素     | $O(1)$     |
| pop_last()   | 删除队尾元素     | $O(1)$     |
| peek_first() | 访问队首元素     | $O(1)$     |
| peek_last()  | 访问队尾元素     | $O(1)$     |

使用C++中已实现的双向队列类（[dequeue.cpp](01_code_cpp\05_chapter_stack_and_queue\dequeue.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <deque>
using namespace std;

void printDeque(deque<int> &deq) {
    cout << "队首[";
    for (size_t i = 0; i < deq.size(); i++) {
        cout << deq[i];
        if (i != deq.size() - 1) {
            cout << ", ";
        }
    }
    cout << "]队尾" << endl;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 创建一个双端队列 */
    deque<int> deq;

    /* 元素入队 */
    deq.push_back(1); // 从队尾入队
    deq.push_back(3);
    deq.push_back(2);
    deq.push_back(5);
    deq.push_back(4);
    cout << "双端队列 deq = [";
    printDeque(deq);

    cout << "]" << endl;
    /* 访问队首元素 */
    int front = deq.front();
    cout << "队首元素 front = " << front << endl;
    /* 访问队尾元素 */
    int back = deq.back();
    cout << "队尾元素 back = " << back << endl;

    /* 从队首出队 */
    deq.pop_front();
    cout << "队首出队元素 popFront = " << front << "，队首出队后 deque = ";
    printDeque(deq);
    /* 从队尾出队 */
    deq.pop_back();
    cout << "队尾出队元素 popBack = " << back << "，队尾出队后 deque = ";
    printDeque(deq);

    /* 获取双向队列的长度 */
    int size = deq.size();
    cout << "双向队列长度 size = " << size << endl;

    /* 判断双向队列是否为空 */
    bool empty = deq.empty();
    cout << "双向队列是否为空 = " << empty << endl;

    return 0;
}
```

### 5.3.2 基于双向链表的双向队列实现

采用“双向链表”作为双向队列的底层数据结构。代码如下（[linkedlist_deque.cpp](01_code_cpp\05_chapter_stack_and_queue\linkedlist_deque.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 双向链表节点 */
struct DoublyListNode
{
    int val;              // 节点值
    DoublyListNode *next; // 后继节点指针
    DoublyListNode *prev; // 前驱节点指针
    DoublyListNode(int val) : val(val), prev(nullptr), next(nullptr) {}
};

/* 基于链表实现的双向队列 */
class LinkedListDequeue
{
private:
    DoublyListNode *front, *rear; // 头节点 front ，尾节点 rear
    int queSize = 0;              // 双向队列的长度

public:
    /* 构造方法 */
    LinkedListDequeue() : front(nullptr), rear(nullptr) {};
    /* 析构方法 */
    ~LinkedListDequeue()
    {
        // 遍历链表删除节点，释放内存
        DoublyListNode *pre, *cur = front;
        while (cur != nullptr)
        {
            pre = cur;
            cur = cur->next;
            delete pre;
        }
    }

    /* 获取双向队列的长度 */
    int size()
    {
        return queSize;
    }

    /* 判断双向队列是否为空 */
    bool isEmpty()
    {
        return size() == 0;
    }

    /* 队首入队 */
    void pushFront(int num)
    {
        DoublyListNode *node = new DoublyListNode(num);
        if (isEmpty())
        {
            front = rear = node;
        }
        else
        {
            node->next = front; // 新节点指向原队首节点
            front->prev = node; // 原队首节点指向新节点
            front = node;       // 更新队首指针，指向新节点
        }
        queSize++;
    }

    /* 队尾入队 */
    void pushBack(int num)
    {
        DoublyListNode *node = new DoublyListNode(num);
        if (isEmpty())
        {
            front = rear = node;
        }
        else
        {
            rear->next = node; // 原队尾节点指向新节点
            node->prev = rear; // 新节点指向原队尾节点
            rear = node;       // 更新队尾指针，指向新节点
        }
        queSize++;
    }

    /* 队首出队 */
    int popFront()
    {
        if (isEmpty())
        {
            throw runtime_error("队列为空，无法出队");
        }
        int num = front->val;                    // 获取队首元素
        DoublyListNode *frontNext = front->next; // 获取队首节点的后继节点
        if (frontNext != nullptr)
        {
            frontNext->prev = nullptr; // 后继节点的前驱指针置空
            front->next = nullptr;     // 原队首节点的后继指针置空
        }
        delete front;      // 删除原队首节点，释放内存
        front = frontNext; // 更新队首指针，指向后继节点
        queSize--;         // 更新双向队列长度
        return num;        // 返回出队的元素
    }

    /* 队尾出队 */
    int popBack()
    {
        if (isEmpty())
        {
            throw runtime_error("队列为空，无法出队");
        }
        int num = rear->val;                   // 获取队尾元素
        DoublyListNode *rearPrev = rear->prev; // 获取队尾节点的前驱节点
        if (rearPrev != nullptr)
        {
            rearPrev->next = nullptr; // 前驱节点的后继指针置空
            rear->prev = nullptr;     // 原队尾节点的前驱指针置空
        }
        delete rear;     // 删除原队尾节点，释放内存
        rear = rearPrev; // 更新队尾指针，指向前驱节点
        queSize--;       // 更新双向队列长度
        return num;      // 返回出队的元素
    }

    /* 访问队首元素 */
    int peekFront()
    {
        if (isEmpty())
            throw out_of_range("双向队列为空");
        return front->val;
    }

    /* 访问队尾元素 */
    int peekBack()
    {
        if (isEmpty())
            throw out_of_range("双向队列为空");
        return rear->val;
    }

    /* 返回数组用于打印 */
    vector<int> toVector()
    {
        DoublyListNode *node = front;
        vector<int> res(size());
        for (int i = 0; i < res.size(); i++)
        {
            res[i] = node->val;
            node = node->next;
        }
        return res;
    }
};

/* 打印 Vector */
void printVector(const vector<int> &vec)
{
    cout << "队首[";
    for (int i = 0; i < vec.size(); i++)
    {
        cout << vec[i];
        if (i < vec.size() - 1)
        {
            cout << ", ";
        }
    }
    cout << "] 队尾" << endl;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化双向队列 */
    LinkedListDequeue *deque = new LinkedListDequeue();
    deque->pushBack(3);
    deque->pushBack(2);
    deque->pushBack(5);
    cout << "双向队列 deque = ";
    printVector(deque->toVector());

    /* 访问元素 */
    int peekFirst = deque->peekFront();
    cout << "队首元素 peekFirst = " << peekFirst << endl;
    int peekLast = deque->peekBack();
    cout << "队尾元素 peekLast = " << peekLast << endl;

    /* 元素入队 */
    deque->pushBack(4);
    cout << "元素 4 队尾入队后 deque =";
    printVector(deque->toVector());
    deque->pushFront(1);
    cout << "元素 1 队首入队后 deque = ";
    printVector(deque->toVector());

    /* 元素出队 */
    int popLast = deque->popBack();
    cout << "队尾出队元素 = " << popLast << "，队尾出队后 deque = ";
    printVector(deque->toVector());
    int popFirst = deque->popFront();
    cout << "队首出队元素 = " << popFirst << "，队首出队后 deque = ";
    printVector(deque->toVector());

    /* 获取双向队列的长度 */
    int size = deque->size();
    cout << "双向队列长度 size = " << size << endl;

    /* 判断双向队列是否为空 */
    bool isEmpty = deque->isEmpty();
    cout << "双向队列是否为空 = " << boolalpha << isEmpty << endl;

    // 释放内存
    delete deque;

    return 0;
}

```

### 5.3.3 基于数组的双向队列实现

使用环形数组来实现双向队列。代码如下（[array_dequeue.cpp](01_code_cpp\05_chapter_stack_and_queue\array_dequeue.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 基于环形数组实现的双向队列 */
class ArrayDequeue
{
private:
    vector<int> nums; // 用于存储双向队列元素的数组
    int front;        // 队首指针，指向双向队首元素
    int queSize;      // 双向队列长度

public:
    ArrayDequeue(int capacity) : front(0), queSize(0)
    {
        nums.resize(capacity); // 初始化数组大小为 capacity
    }

    ~ArrayDequeue()
    {
        // vector 会自动管理内存，无需手动释放
    }

    /* 获取双向队列的容量 */
    int capacity()
    {
        return nums.size();
    }

    /* 获取双向队列的长度 */
    int size()
    {
        return queSize;
    }

    /* 判断双向队列是否为空 */
    bool isEmpty()
    {
        return queSize == 0;
    }

    /* 计算环形数组索引 */
    int index(int i)
    {
        // 通过取余操作实现数组首尾相连
        // 当 i 越过数组尾部后，回到头部
        // 当 i 越过数组头部后，回到尾部
        return (capacity() + i) % capacity();
    }

    /* 队首入队 */
    void pushFront(int num)
    {
        if (queSize == capacity())
        {
            throw runtime_error("队列已满，无法入队");
        }
        front = index(front - 1); // 更新队首指针，向前移动一位
        nums[front] = num;        // 在新的队首位置插入元素
        queSize++;                // 更新双向队列长度
    }

    /* 队尾入队 */
    void pushBack(int num)
    {
        if (queSize == capacity())
        {
            throw runtime_error("队列已满，无法入队");
        }
        // 计算队尾位置的索引，队尾位置在队首指针后 queSize 个位置
        int rearIndex = index(front + queSize);
        // 将 num 添加至队尾
        nums[rearIndex] = num; // 在队尾位置插入元素
        queSize++;             // 更新双向队列长度
    }

    /* 队首出队 */
    int popFront()
    {
        if (isEmpty())
        {
            throw runtime_error("队列为空，无法出队");
        }
        int num = nums[front];    // 获取队首元素
        front = index(front + 1); // 更新队首指针，向后移动一位
        queSize--;                // 更新双向队列长度
        return num;               // 返回出队的元素
    }

    /* 队尾出队 */
    int popBack()
    {
        if (isEmpty())
        {
            throw runtime_error("队列为空，无法出队");
        }
        // 计算队尾位置的索引
        int rearIndex = index(front + queSize - 1);
        int num = nums[rearIndex]; // 获取队尾元素
        queSize--;                 // 更新双向队列长度
        return num;                // 返回出队的元素
    }

    /* 访问队首元素 */
    int peekFront()
    {
        if (isEmpty())
            throw out_of_range("双向队列为空");
        return nums[front];
    }

    /* 访问队尾元素 */
    int peekBack()
    {
        if (isEmpty())
            throw out_of_range("双向队列为空");
        // 计算尾元素索引
        int last = index(front + queSize - 1);
        return nums[last];
    }

    /* 将数组转化为 Vector 并返回 */
    vector<int> toVector()
    {
        // 仅转换有效长度范围内的列表元素
        vector<int> arr(queSize);
        for (int i = 0, j = front; i < queSize; i++, j++)
        {
            arr[i] = nums[index(j)]; // 通过 index 函数计算环形数组索引
        }
        return arr;
    }
};

void printVector(vector<int> vec)
{
    bool firstElement = true;
    cout << "队首[";
    for (const auto &value : vec)
    {
        if (firstElement)
        {
            firstElement = false;
        }
        else
        {
            cout << ", ";
        }
        cout << value;
    }
    cout << "]队尾" << endl;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出为 UTF-8 编码，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化队列 */
    int capacity = 10;
    ArrayDequeue *deque = new ArrayDequeue(capacity);
    deque->pushBack(3);
    deque->pushBack(2);
    deque->pushBack(5);
    cout << "双向队列 deque = ";
    printVector(deque->toVector());

    /* 访问元素 */
    int peekFront = deque->peekFront();
    cout << "队首元素 peekFront = " << peekFront << endl;
    int peekBack = deque->peekBack();
    cout << "队尾元素 peekBack = " << peekBack << endl;

    /* 队首入队 */
    deque->pushBack(4);
    cout << "元素 4 队尾入队后 deque = ";
    printVector(deque->toVector());
    deque->pushFront(1);
    cout << "元素 1 队首入队后 deque = ";
    printVector(deque->toVector());

    /* 元素出队 */
    int popBack = deque->popBack();
    cout << "队尾出队元素 = " << popBack << "，队尾出队后 deque = ";
    printVector(deque->toVector());
    int popFront = deque->popFront();
    cout << "队首出队元素 = " << popFront << "，队首出队后 deque = ";
    printVector(deque->toVector());

    /* 获取队列的长度 */
    int size = deque->size();
    cout << "双向队列长度 size = " << size << endl;

    /* 判断队列是否为空 */
    bool empty = deque->isEmpty();
    cout << "双向队列是否为空 = " << empty << endl;

    // 释放内存
    delete deque;

    return 0;
}

```

### 5.3.4 双向队列应用

双向队列可以实现栈与队列的所有应用场景，同时提供更高的自由度。

软件的“撤销”功能限制撤销的步数时，核心逻辑仍然遵循栈的先入后出原则，双向队列的栈底（队首）执行删除操作来限制步数。



## 5.4 撤销（undo）和反撤销（redo）的实现

使用两个栈，栈A用于撤销，栈B用于反撤销。

- 每当用户执行一个操作，将这个操作压入栈A，并清空栈B。
- 当用户执行“撤销”时，从栈A中弹出最近的操作，并将其压入栈B。
- 当用户执行“反撤销”时，从栈B中弹出最近的操作，并将其压入栈A。





# 第6章 哈希表

## 6.1 哈希表

**哈希表（hash table）**，又称散列表，它通过建立键key与值value之间的映射，实现高效的元素查询。

向哈希表中输入一个键key，则可以在$O(1)$时间内获取对应的值value。

元素查询效率对比：

|          | 数组   | 链表   | 哈希表 |
| :------- | :----- | :----- | :----- |
| 查找元素 | $O(n)$ | $O(n)$ | $O(1)$ |
| 添加元素 | $O(1)$ | $O(1)$ | $O(1)$ |
| 删除元素 | $O(n)$ | $O(n)$ | $O(1)$ |

### 6.1.1 哈希表常用操作

哈希表的常见操作包括：初始化、查询操作、添加键值对和删除键值对等，示例代码如下（[hash_map.cpp](01_code_cpp\06_chapter_hashing\hash_map.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <unordered_map>
using namespace std;

void printHashMap(unordered_map<int, string> map)
{
    for (auto kv : map)
    {
        cout << "    " << kv.first << " -> " << kv.second << '\n';
    }
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 初始化哈希表 */
    unordered_map<int, string> map;

    /* 添加操作 */
    // 在哈希表中添加键值对 (key, value)
    map[12836] = "小哈";
    map[15937] = "小啰";
    map[16750] = "小算";
    map[13276] = "小法";
    map[10583] = "小鸭";
    cout << "\n添加完成后，哈希表为\n    Key -> Value" << endl;
    printHashMap(map);

    /* 查询操作 */
    // 向哈希表中输入键 key ，得到值 value
    string name = map[15937];
    cout << "\n输入学号 15937 ，查询到姓名 " << name << endl;

    /* 删除操作 */
    // 在哈希表中删除键值对 (key, value)
    map.erase(10583);
    cout << "\n删除 10583 后，哈希表为\n    Key -> Value" << endl;
    printHashMap(map);

    /* 遍历哈希表 */
    // 遍历键值对 Key->Value
    cout << "\n遍历键值对 Key->Value" << endl;
    for (auto kv : map)
    {
        cout << "    " << kv.first << " -> " << kv.second << endl;
    }
    cout << "\n使用迭代器遍历 Key->Value" << endl;
    for (auto iter = map.begin(); iter != map.end(); iter++)
    {
        cout << "    " << iter->first << "->" << iter->second << endl;
    }
    cout << "\n使用结构化绑定遍历 Key->Value" << endl;
    for (auto &[key, value] : map)
    {
        cout << "    " << key << "->" << value << endl;
    }
    // 遍历键 Key
    cout << "\n遍历键Key: ";
    for (auto kv : map)
    {
        cout << kv.first << " ";
    }
    cout << "\n使用迭代器遍历 Key: ";
    for (auto iter = map.begin(); iter != map.end(); iter++)
    {
        cout << iter->first << " " ;
    }
    cout << "\n使用结构化绑定遍历 Key: ";
    for (auto &[key, _] : map)
    {
        cout << key << " ";
    }
    cout << endl;

    // 遍历值 value
    cout << "\n遍历值 Value: ";
    for (auto kv : map)
    {
        cout << kv.second << " ";
    }
    cout << "\n使用迭代器遍历 Value: ";
    for (auto iter = map.begin(); iter != map.end(); iter++)
    {
        cout << iter->second << " " ;
    }
    cout << "\n使用结构化绑定遍历 Value: ";
    for (auto &[_, value] : map)
    {
        cout << value << " ";
    }
    cout << endl;

    return 0;
}

```

### 6.1.2 哈希表简单实现

仅用一个数组来实现哈希表，数组中的每个空位称为**桶（bucket）**，每个桶可存储一个键值对。

**哈希函数（hash function）**的作用是将一个较大的输入空间（所有key）映射到一个较小的输出空间（所有桶，即数组索引），得到该key对应的键值对在数组中的存储位置。

哈希函数的计算过程：（1）通过某个哈希算法hash()计算哈希值；（2）哈希值对桶数量capacity取模。

```c++
index = hash(key) % capacity
```

一个简单哈希表实现如下所示（[array_hash_map.cpp](01_code_cpp\06_chapter_hashing\array_hash_map.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 键值对 */
struct Pair
{
public:
    int key;
    string val;
    Pair(int key, string val)
    {
        this->key = key;
        this->val = val;
    }
};

/* 基于数组实现的哈希表 */
class ArrayHashMap
{
private:
    vector<Pair *> buckets;

public:
    ArrayHashMap()
    {
        // 初始化数组，包含 100 个桶
        buckets = vector<Pair *>(100);
    }

    ~ArrayHashMap()
    {
        // 释放内存
        for (const auto &bucket : buckets)
        {
            delete bucket;
        }
        buckets.clear();
    }

    /* 哈希函数 */
    int hashFunc(int key)
    {
        int index = key % 100;
        return index;
    }

    /* 查询操作 */
    string get(int key)
    {
        int index = hashFunc(key);
        Pair *pair = buckets[index];
        if (pair == nullptr)
            return "";
        return pair->val;
    }

    /* 添加操作 */
    void put(int key, string val)
    {
        Pair *pair = new Pair(key, val);
        int index = hashFunc(key);
        buckets[index] = pair;
    }

    /* 删除操作 */
    void remove(int key)
    {
        int index = hashFunc(key);
        // 释放内存并置为 nullptr
        delete buckets[index];
        buckets[index] = nullptr;
    }

    /* 获取所有键值对 */
    vector<Pair *> pairSet()
    {
        vector<Pair *> pairSet;
        for (Pair *pair : buckets)
        {
            if (pair != nullptr)
            {
                pairSet.push_back(pair);
            }
        }
        return pairSet;
    }

    /* 获取所有键 */
    vector<int> keySet()
    {
        vector<int> keySet;
        for (Pair *pair : buckets)
        {
            if (pair != nullptr)
            {
                keySet.push_back(pair->key);
            }
        }
        return keySet;
    }

    /* 获取所有值 */
    vector<string> valueSet()
    {
        vector<string> valueSet;
        for (Pair *pair : buckets)
        {
            if (pair != nullptr)
            {
                valueSet.push_back(pair->val);
            }
        }
        return valueSet;
    }

    /* 打印哈希表 */
    void print()
    {
        for (Pair *kv : pairSet())
        {
            cout << kv->key << " -> " << kv->val << endl;
        }
    }
};

/* Driver Code */
int main() {
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    /* 初始化哈希表 */
    ArrayHashMap map = ArrayHashMap();

    /* 添加操作 */
    // 在哈希表中添加键值对 (key, value)
    map.put(12836, "小哈");
    map.put(15937, "小啰");
    map.put(16750, "小算");
    map.put(13276, "小法");
    map.put(10583, "小鸭");
    cout << "\n添加完成后，哈希表为\nKey -> Value" << endl;
    map.print();

    /* 查询操作 */
    // 向哈希表中输入键 key ，得到值 value
    string name = map.get(15937);
    cout << "\n输入学号 15937 ，查询到姓名 " << name << endl;

    /* 删除操作 */
    // 在哈希表中删除键值对 (key, value)
    map.remove(10583);
    cout << "\n删除 10583 后，哈希表为\nKey -> Value" << endl;
    map.print();

    /* 遍历哈希表 */
    cout << "\n遍历键值对 Key->Value" << endl;
    for (auto kv : map.pairSet()) {
        cout << kv->key << " -> " << kv->val << endl;
    }

    cout << "\n单独遍历键 Key" << endl;
    for (auto key : map.keySet()) {
        cout << key << endl;
    }

    cout << "\n单独遍历值 Value" << endl;
    for (auto val : map.valueSet()) {
        cout << val << endl;
    }

    return 0;
}

```

### 6.1.3 哈希冲突与扩容

输入空间往往远大于输出空间，理论上一定存在“**多个输入对应相同输出**”的情况。例如12836和20336的hash值相同：

```c++
12836 % 100 = 36
20336 % 100 = 36
```

**哈希冲突（hash collision）**是多个输入对应同一输出的情况。

通过**扩容哈希表**来减少哈希冲突的概率。

**负载因子（load factor）**是哈希表的元素数量除以桶数量，用于衡量哈希冲突的严重程度，也常作为哈希表扩容的触发条件。



## 6.2 哈希冲突

哈希表扩容需要进行大量的数据搬运与哈希值计算，效率低下，采用以下策略：

- 改良哈希表数据结构，使得哈希表可以在出现哈希冲突时正常工作。
- 仅在必要时，即当哈希冲突比较严重时，才执行扩容操作。

结构改良方法主要包括“**链式地址**”和“**开放寻址**”。

### 6.2.1 链式地址

**链式地址（separate chaining）**将单个元素转换为链表，将键值对作为链表节点，将所有发生冲突的键值对都存储在同一链表中。

缺点：

- 占用空间增大：保存地支
- 查询慢

使用列表（动态数组）代替链表；链式地址哈希表的简单实现（[hash_map_chaining.cpp](01_code_cpp\06_chapter_hashing\hash_map_chaining.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 键值对 */
struct Pair
{
public:
    int key;
    string val;
    Pair(int key, string val)
    {
        this->key = key;
        this->val = val;
    }
};

/* 链式地址哈希表 */
class HashMapChaining
{
private:
    int size;                       // 键值对数量
    int capacity;                   // 哈希表容量
    double loadThres;               // 触发扩容的负载因子阈值
    int extendRatio;                // 扩容倍数
    vector<vector<Pair *>> buckets; // 桶数组

public:
    /* 构造方法 */
    HashMapChaining() : size(0), capacity(4), loadThres(2.0 / 3.0), extendRatio(2)
    {
        buckets.resize(capacity);
    }

    /* 析构方法 */
    ~HashMapChaining()
    {
        for (auto &bucket : buckets)
        {
            for (Pair *pair : bucket)
            {
                // 释放内存
                delete pair;
            }
        }
    }

    /* 哈希函数 */
    int hashFunc(int key)
    {
        return key % capacity;
    }

    /* 负载因子 */
    double loadFactor()
    {
        return (double)size / (double)capacity;
    }

    /* 查询操作 */
    string get(int key)
    {
        int index = hashFunc(key);
        // 遍历桶，若找到 key ，则返回对应 val
        for (Pair *pair : buckets[index])
        {
            if (pair->key == key)
            {
                return pair->val;
            }
        }
        // 若未找到 key ，则返回空字符串
        return "";
    }

    /* 添加操作 */
    void put(int key, string val)
    {
        // 当负载因子超过阈值时，执行扩容
        if (loadFactor() > loadThres)
        {
            extend();
        }
        int index = hashFunc(key);
        // 遍历桶，若遇到指定 key ，则更新对应 val 并返回
        for (Pair *pair : buckets[index])
        {
            if (pair->key == key)
            {
                pair->val = val;
                return;
            }
        }
        // 若无该 key ，则将键值对添加至尾部
        buckets[index].push_back(new Pair(key, val));
        size++;
    }

    /* 删除操作 */
    void remove(int key)
    {
        int index = hashFunc(key);
        auto &bucket = buckets[index];
        // 遍历桶，从中删除键值对
        for (int i = 0; i < bucket.size(); i++)
        {
            if (bucket[i]->key == key)
            {
                Pair *tmp = bucket[i];
                bucket.erase(bucket.begin() + i); // 从中删除键值对
                delete tmp;                       // 释放内存
                size--;
                return;
            }
        }
    }

    /* 扩容哈希表 */
    void extend()
    {
        // 暂存原哈希表
        vector<vector<Pair *>> bucketsTmp = buckets;
        // 初始化扩容后的新哈希表
        capacity *= extendRatio;
        buckets.clear();
        buckets.resize(capacity);
        size = 0;
        // 将键值对从原哈希表搬运至新哈希表
        for (auto &bucket : bucketsTmp)
        {
            for (Pair *pair : bucket)
            {
                put(pair->key, pair->val);
                // 释放内存
                delete pair;
            }
        }
    }

    /* 打印哈希表 */
    void print()
    {
        for (auto &bucket : buckets)
        {
            cout << "[";
            for (Pair *pair : bucket)
            {
                cout << pair->key << " -> " << pair->val << ", ";
            }
            cout << "]\n";
        }
    }
};

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化哈希表 */
    HashMapChaining map = HashMapChaining();

    /* 添加操作 */
    // 在哈希表中添加键值对 (key, value)
    map.put(12836, "小哈");
    map.put(15937, "小啰");
    map.put(16750, "小算");
    map.put(13276, "小法");
    map.put(10583, "小鸭");
    cout << "\n添加完成后，哈希表为\nKey -> Value" << endl;
    map.print();

    /* 查询操作 */
    // 向哈希表中输入键 key ，得到值 value
    string name = map.get(13276);
    cout << "\n输入学号 13276 ，查询到姓名 " << name << endl;

    /* 删除操作 */
    // 在哈希表中删除键值对 (key, value)
    map.remove(12836);
    cout << "\n删除 12836 后，哈希表为\nKey -> Value" << endl;
    map.print();

    return 0;
}

```

当链表很长时，查询效率$O(n)$很差。此时可以将链表转换为“**AVL树**”或“**红黑树**”，从而将查询操作的时间复杂度优化至$O(\log n)$。

### 6.2.2 开放寻址

**开放寻址（open addressing）**不引入额外的数据结构，而是通过“多次探测”来处理哈希冲突，探测方式主要包括**线性探测**、平方探测和**多次哈希**等。

#### （1）线性探测

线性探测采用固定步长的线性搜索来进行探测。哈希冲突时，数据被依次存储在该桶以及之后的桶里。

线性探测容易产生“聚集现象”。连续被占用的位置越长，这些连续位置发生哈希冲突的可能性越大。

我们不能在开放寻址哈希表中**直接删除元素**。因为删除元素会在数组内产生一个空桶None；在查询元素时，线性探测到该空桶就会返回，就无法再被访问到该空桶之后的所有元素。

**懒删除（lazy deletion）机制**利用一个常量TOMBSTONE来标记这个被移除的桶。

- None和TOMBSTONE都代表空桶
- 线性探测到TOMBSTONE时应该继续遍历后面的元素

懒删除可能会加速哈希表的性能退化；删除增加TOMBSTONE标记，随着删除越多，线性探测越长。

- 线性探测中记录首个TOMBSTONE的索引
- 将搜索到的目标元素放到该TOMBSTONE的位置

一个包含懒删除的开放寻址（线性探测）哈希表（[hash_map_open_addressing.cpp](01_code_cpp\06_chapter_hashing\hash_map_open_addressing.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 键值对 */
struct Pair
{
public:
    int key;
    string val;
    Pair(int key, string val)
    {
        this->key = key;
        this->val = val;
    }
};

/* 开放寻址哈希表 */
class HashMapOpenAddressing
{
private:
    int size;                             // 键值对数量
    int capacity = 4;                     // 哈希表容量
    const double loadThres = 2.0 / 3.0;   // 触发扩容的负载因子阈值
    const int extendRatio = 2;            // 扩容倍数
    vector<Pair *> buckets;               // 桶数组
    Pair *TOMBSTONE = new Pair(-1, "-1"); // 删除标记

public:
    /* 构造方法 */
    HashMapOpenAddressing() : size(0), buckets(capacity, nullptr)
    {
    }

    /* 析构方法 */
    ~HashMapOpenAddressing()
    {
        for (Pair *pair : buckets)
        {
            if (pair != nullptr && pair != TOMBSTONE)
            {
                delete pair;
            }
        }
        delete TOMBSTONE;
    }

    /* 哈希函数 */
    int hashFunc(int key)
    {
        return key % capacity;
    }

    /* 负载因子 */
    double loadFactor()
    {
        return (double)size / capacity;
    }

    /* 搜索 key 对应的桶索引 */
    int findBucket(int key)
    {
        int index = hashFunc(key);
        int firstTombstone = -1;
        // 线性探测，当遇到空桶时跳出
        while (buckets[index] != nullptr)
        {
            // 若遇到 key ，返回对应的桶索引
            if (buckets[index]->key == key)
            {
                // 若之前遇到了删除标记，则将键值对移动至该索引处
                if (firstTombstone != -1)
                {
                    buckets[firstTombstone] = buckets[index];
                    buckets[index] = TOMBSTONE;
                    return firstTombstone; // 返回移动后的桶索引
                }
                return index; // 返回桶索引
            }
            // 记录遇到的首个删除标记
            if (firstTombstone == -1 && buckets[index] == TOMBSTONE)
            {
                firstTombstone = index;
            }
            // 计算桶索引，越过尾部则返回头部
            index = (index + 1) % capacity;
        }
        // 若 key 不存在，则返回添加点的索引
        return firstTombstone == -1 ? index : firstTombstone;
    }

    /* 查询操作 */
    string get(int key)
    {
        // 搜索 key 对应的桶索引
        int index = findBucket(key);
        // 若找到键值对，则返回对应 val
        if (buckets[index] != nullptr && buckets[index] != TOMBSTONE)
        {
            return buckets[index]->val;
        }
        // 若键值对不存在，则返回空字符串
        return "";
    }

    /* 添加操作 */
    void put(int key, string val)
    {
        // 当负载因子超过阈值时，执行扩容
        if (loadFactor() > loadThres)
        {
            extend();
        }
        // 搜索 key 对应的桶索引
        int index = findBucket(key);
        // 若找到键值对，则覆盖 val 并返回
        if (buckets[index] != nullptr && buckets[index] != TOMBSTONE)
        {
            buckets[index]->val = val;
            return;
        }
        // 若键值对不存在，则添加该键值对
        buckets[index] = new Pair(key, val);
        size++;
    }

    /* 删除操作 */
    void remove(int key)
    {
        // 搜索 key 对应的桶索引
        int index = findBucket(key);
        // 若找到键值对，则用删除标记覆盖它
        if (buckets[index] != nullptr && buckets[index] != TOMBSTONE)
        {
            delete buckets[index];
            buckets[index] = TOMBSTONE;
            size--;
        }
    }

    /* 扩容哈希表 */
    void extend()
    {
        // 暂存原哈希表
        vector<Pair *> bucketsTmp = buckets;
        // 初始化扩容后的新哈希表
        capacity *= extendRatio;
        buckets = vector<Pair *>(capacity, nullptr);
        size = 0;
        // 将键值对从原哈希表搬运至新哈希表
        for (Pair *pair : bucketsTmp)
        {
            if (pair != nullptr && pair != TOMBSTONE)
            {
                put(pair->key, pair->val);
                delete pair;
            }
        }
    }

    /* 打印哈希表 */
    void print()
    {
        for (Pair *pair : buckets)
        {
            if (pair == nullptr)
            {
                cout << "nullptr" << endl;
            }
            else if (pair == TOMBSTONE)
            {
                cout << "TOMBSTONE" << endl;
            }
            else
            {
                cout << pair->key << " -> " << pair->val << endl;
            }
        }
    }
};

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文字符
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    // 初始化哈希表
    HashMapOpenAddressing hashmap;

    // 添加操作
    // 在哈希表中添加键值对 (key, val)
    hashmap.put(12836, "小哈");
    hashmap.put(15937, "小啰");
    hashmap.put(16750, "小算");
    hashmap.put(13276, "小法");
    hashmap.put(10583, "小鸭");
    cout << "\n添加完成后，哈希表为\nKey -> Value" << endl;
    hashmap.print();

    // 查询操作
    // 向哈希表中输入键 key ，得到值 val
    string name = hashmap.get(13276);
    cout << "\n输入学号 13276 ，查询到姓名 " << name << endl;

    // 删除操作
    // 在哈希表中删除键值对 (key, val)
    hashmap.remove(16750);
    cout << "\n删除 16750 后，哈希表为\nKey -> Value" << endl;
    hashmap.print();
    return 0;
}

```

#### （2）平方探测

平方探测跳过“探测次数的平方”的步数，即$1,4,9,\dots$步。

优势：平方距离，缓解线性探测的聚集效应，数据分布得更加均匀。

劣势：仍然存在聚集现象；可能不会探测整个哈希表，有空桶平反探测也可能无法访问。

#### （3）多次哈希

使用多个哈希函数$f_1(x)$、$f_2(x)$、$f_3(x)$、$\dots$进行探测。第$n$次探测，使用$f_n(x)$进行探测。

多次哈希方法不易产生聚集，但多个哈希函数会带来额外的计算量。



## 6.3 哈希算法

无论是开放寻址还是链式地址，它们只能保证哈希表可以在发生冲突时正常工作，而无法减少哈希冲突的发生。

为了降低哈希冲突的发生概率，我们应当将注意力集中在哈希算法 hash() 的设计上。

### 6.3.1 哈希算法的目标

哈希算法的特点：

- 确定性：同输入同输出
- 效率高：计算速度快
- 均匀分布：应使键值对均匀分布在哈希表中

哈希算法的其他应用：

- 密码存储
- 数据完整性检查

哈希算法的用于密码的安全特性：

- 单向行：哈希值不能反推原值
- 抗碰撞性：不同输入，哈希不同
- 血崩效应：输入小变化，输出大变化

“均匀分布”与“抗碰撞性”是两个独立的概念：key%100，均匀分布，但过于简单无法抗碰撞。

### 6.3.2 哈希算法的设计

一些简单的哈希算法：

- 加法哈希：每个字符的ASCII码相加，总和作为哈希值。
- 乘法哈希：每轮乘以一个常数，将各个字符的ASCII码累积到哈希值。
- 异或哈希：每个元素通过异或操作累积到一个哈希值中。
- 旋转哈希：每轮旋转操作，将各个字符的ASCII码累积到哈希值。

简单哈希算法的实现（[simple_hash.cpp](01_code_cpp\06_chapter_hashing\simple_hash.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
using namespace std;

/* 加法哈希 */
int addHash(string key) {
    long long hash = 0;
    const int MODULUS = 1000000007;
    for (unsigned char c : key) {
        hash = (hash + (int)c) % MODULUS;
    }
    return (int)hash;
}

/* 乘法哈希 */
int mulHash(string key) {
    long long hash = 0;
    const int MODULUS = 1000000007;
    for (unsigned char c : key) {
        hash = (31 * hash + (int)c) % MODULUS;
    }
    return (int)hash;
}

/* 异或哈希 */
int xorHash(string key) {
    int hash = 0;
    const int MODULUS = 1000000007;
    for (unsigned char c : key) {
        hash ^= (int)c;
    }
    return hash & MODULUS;
}

/* 旋转哈希 */
int rotHash(string key) {
    long long hash = 0;
    const int MODULUS = 1000000007;
    for (unsigned char c : key) {
        hash = ((hash << 4) ^ (hash >> 28) ^ (int)c) % MODULUS;
    }
    return (int)hash;
}

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    string key = "Hello 算法";

    int hash = addHash(key);
    cout << "加法哈希值为 " << hash << endl;

    hash = mulHash(key);
    cout << "乘法哈希值为 " << hash << endl;

    hash = xorHash(key);
    cout << "异或哈希值为 " << hash << endl;

    hash = rotHash(key);
    cout << "旋转哈希值为 " << hash << endl;

    return 0;
}

```

使用**大质数作为模数**，可以最大化地保证哈希值的均匀分布。

合数$9$可以被$3$整除，当其作为模数时，所有能被$3$整除的key会被映射到$0$、$3$、$6$这三个哈希值。当输入key满足这种等差数列时，会出现聚堆，从而加重哈希冲突。
$$
\begin{align*}
\text{modulus} &= 9 \\
\text{key} &= \{0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 33, \dots\} \\
\text{hash} &= \{0, 3, 6, 0, 3, 6, 0, 3, 6, 0, 3, 6, \dots\}
\end{align*}
$$
质数$13$作为模数，均匀性增加。
$$
\begin{align*}
\text{modulus} &= 13 \\
\text{key} &= \{0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 33, \dots\} \\
\text{hash} &= \{0, 3, 6, 9, 12, 2, 5, 8, 11, 1, 4, 7, \dots\}
\end{align*}
$$

### 6.3.3 常见哈希算法

|              | MD5                            | SHA-1            | SHA-2                        | SHA-3               |
| :----------- | :----------------------------- | :--------------- | :--------------------------- | :------------------ |
| **推出时间** | 1992                           | 1995             | 2002                         | 2008                |
| **输出长度** | 128 bit                        | 160 bit          | 256/512 bit                  | 224/256/384/512 bit |
| **哈希冲突** | 较多                           | 较多             | 很少                         | 很少                |
| **安全等级** | 低，已被成功攻击               | 低，已被成功攻击 | 高                           | 高                  |
| **应用**     | 已被弃用，仍用于数据完整性检查 | 已被弃用         | 加密货币交易验证、数字签名等 | 可用于替代 SHA-2    |

### 6.3.4 数据结构的哈希值

在C++中，内置std:hash()仅提供基本数据类型的哈希值计算。 数组、对象的哈希值计算需要自行实现。代码如下（[built_in_hash.cpp](01_code_cpp\06_chapter_hashing\built_in_hash.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
using namespace std;

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    int num = 3;
    size_t hashNum = hash<int>()(num);
    cout << "整数 " << num << " 的哈希值为 " << hashNum << "\n";

    bool bol = true;
    size_t hashBol = hash<bool>()(bol);
    cout << "布尔量 " << bol << " 的哈希值为 " << hashBol << "\n";

    double dec = 3.14159;
    size_t hashDec = hash<double>()(dec);
    cout << "小数 " << dec << " 的哈希值为 " << hashDec << "\n";

    string str = "Hello 算法";
    size_t hashStr = hash<string>()(str);
    cout << "字符串 " << str << " 的哈希值为 " << hashStr << "\n";

    // 在 C++ 中，内置 std:hash() 仅提供基本数据类型的哈希值计算
    // 数组、对象的哈希值计算需要自行实现
}

```

只有不可变对象才可作为哈希表的key。可变对象（例如列表）内容变了，哈希值也变了。

自定义对象哈希值通常是基于内存地址生成，可哈希。

## 6.4 哈希总结

（1）哈希表底层实现是数组、链表、二叉树，但效率可以比它们更高的原因：

- 空间换时间
- 特定场景下时间效率高
- 时间复杂度可能劣化

（2）多次哈希是开放寻址的一种，也有不能直接删除元素的缺陷，需要用标志

（3）但当key可能是其他类型（例如字符串）时，就需要借助哈希函数将key映射为数组索引。





# 第7章 树

## 7.1 二叉树

**二叉树（binary tree）**是一种非线性数据结构，代表“祖先”与“后代”之间的派生关系，体现了“一分为二”的分治逻辑。

每个节点都有两个引用（指针），分别指向**左子节点（left-child node）**和**右子节点（right-child node）**，该节点被称为这两个子节点的**父节点（parent node）**。

我们将二叉树节点的左子节点及其以下节点形成的树称为该节点的**左子树（left subtree）**，同理可得**右子树（right subtree）**。

在二叉树中，除叶节点外，其他所有节点都包含子节点和非空子树。

### 7.1.1 二叉树常见术语

- 根节点（root node）：位于二叉树顶层的节点，没有父节点。l例如Node1。
- 叶节点（leaf node）：没有子节点的节点，其两个指针均指向 None 。例如Node5、8、9、12、14、15。
- 边（edge）：连接两个节点的线段，即节点引用（指针）。
- 节点所在的层（level）：从顶至底递增，根节点所在层为 1 。
- 节点的度（degree）：节点的子节点的数量。在二叉树中，度的取值范围是 0、1、2 。
- 二叉树的高度（height）：从根节点到最远叶节点所经过的边的数量。
- 节点的深度（depth）：从根节点到该节点所经过的边的数量。
- 节点的高度（height）：从距离该节点最远的叶节点到该节点所经过的边的数量。

```tex
....................................Node1.......................................
    ^                               |                                       ^
    |                               |                                       |
Node2 depth=1           +-----------+-------------------+                   |
    |                   |                               |                   |
    v                   |                               |                   |
........................Node2                           Node3               |
    ^                   |                               |           BinaryTree Height=3
    |           +-------+-------+               +-------+-------+           |
    |           |               |               |               |           |
Node2 Height=2  Node4           Node5           Node6           Node7       |
    |           |                               |               |           |
    |       +---+---+                       +---+           +---+---+       |
    v       |       |                       |               |       |       v
............Node8   Node9                   Node12          Node14  Node15......
```

### 7.1.3 二叉树基本操作

初始化二叉树、插入与删除节点，代码如下（[binary_tree.cpp](01_code_cpp\07_chapter_tree\binary_tree.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
using namespace std;

/* 二叉树节点结构体 */
struct TreeNode 
{
    int val;          // 节点值
    TreeNode *left;   // 左子节点指针
    TreeNode *right;  // 右子节点指针
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// freeMemoryTree和printTree函数在文件里
// ....

int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 初始化二叉树 */
    // 初始化节点
    TreeNode *n1 = new TreeNode(1);
    TreeNode *n2 = new TreeNode(2);
    TreeNode *n3 = new TreeNode(3);
    TreeNode *n4 = new TreeNode(4);
    TreeNode *n5 = new TreeNode(5);
    // 构建节点之间的引用（指针）
    n1->left = n2;
    n1->right = n3;
    n2->left = n4;
    n2->right = n5;
    cout << endl << "初始化二叉树\n" << endl;
    printTree(n1,nullptr,false);

    /* 插入与删除节点 */
    TreeNode *P = new TreeNode(0);
    // 在 n1 -> n2 中间插入节点 P
    n1->left = P;
    P->left = n2;
    cout << endl << "插入节点 P 后\n" << endl;
    printTree(n1,nullptr,false);

    // 删除节点 P
    n1->left = n2;
    delete P; // 释放内存
    cout << endl << "删除节点 P 后\n" << endl;
    printTree(n1,nullptr,false);

    // 释放内存
    freeMemoryTree(n1);
    return 0;
}

```

### 7.1.3 常见二叉树类型

#### （1）完美二叉树

**完美二叉树（perfect binary tree）**，也称**满二叉树**，所有层的节点都被完全填满。

叶子节点的度为$0$，其余节点的度为$2$。

若树的高度为$h$，则节点总数为$2^{h+1}-1$。（第一项树高为0，树高为h时候，有h+1项，按照等比数列公式可得）。
$$
\begin{align*}
h=0\text{时}&:2^0=1 \\
h=1\text{时}&:2^1+2^0=3 \\
\dots \\
\text{高度为}h\text{时}&:\underbrace{2^h + 2^{h-1} + \dots + 2^1 + 2^0}_{\text{共 } h+1 \text{ 项}} \\
\text{由等比数列公式}&: S_n== \frac{a_1(q^n-1)}{q-1}=\frac{1\times(2^{h+1}-1)}{2-1}
\end{align*}
$$

#### （2）完全二叉树

**完全二叉树（complete binary tree）**仅允许最底层的节点不完全填满，且最底层的节点必须从左至右依次连续填充。

完美二叉树也是一棵完全二叉树。

#### （3）完满二叉树

**完满二叉树（full binary tree）**除了叶节点之外，其余所有节点都有两个子节点。

#### （4）平衡二叉树

**平衡二叉树（balanced binary tree）**中任意节点的左子树和右子树的高度之差的绝对值不超过 1 。

### 7.1.4 二叉树的退化

当二叉树的每层节点都被填满时，达到“完美二叉树”；而当所有节点都偏向一侧时，二叉树退化为“链表”。

- 完美二叉树是理想情况，可以充分发挥二叉树“分治”的优势。
- 链表则是另一个极端，各项操作都变为线性操作，时间复杂度退化至$O(n)$。

二叉树的最佳结构与最差结构：

|                                 | 完美二叉树        | 链表    |
| :------------------------------ | :---------------- | :------ |
| **第 $i$ 层的节点数量**         | $2^{i-1}$         | 1       |
| **高度为 $h$ 的树的叶节点数量** | $2^h$             | 1       |
| **高度为 $h$ 的树的节点总数**   | $2^{h+1} - 1$     | $h + 1$ |
| **节点总数为 $n$ 的树的高度**   | $\log_2(n+1) - 1$ | $n - 1$ |



## 7.2 二叉树遍历

二叉树常见的遍历方式包括层序遍历、前序遍历、中序遍历和后序遍历等。

### 7.2.1 层序遍历

**层序遍历（level-order traversal）**从顶部到底部逐层遍历二叉树，并在每一层按照从左到右的顺序访问节点。

层序遍历本质上属于**广度优先遍历（breadth-first traversal）**，也称**广度优先搜索（breadth-first search, BFS）**，它体现了一种**“一圈一圈向外扩展”**的逐层遍历方式。

<img src="hellAlg.assets/image-20260514121554175.png" alt="image-20260514121554175" style="zoom: 67%;" />

#### （1）代码实现

广度优先遍历通常借助“队列”来实现。将每一层入队，最左边的先入队。代码如下（[binary_tree_bfs.cpp](01_code_cpp\07_chapter_tree\binary_tree_bfs.cpp)）：

```c++
/* 层序遍历 */
vector<int> levelOrder(TreeNode *root)
{
    // 初始化队列，加入根节点
    queue<TreeNode *> queue;
    queue.push(root);
    // 初始化一个列表，用于保存遍历序列
    vector<int> vec;
    while (!queue.empty())
    {
        TreeNode *node = queue.front();
        queue.pop();              // 队列出队
        vec.push_back(node->val); // 保存节点值
        if (node->left != nullptr)
            queue.push(node->left); // 左子节点入队
        if (node->right != nullptr)
            queue.push(node->right); // 右子节点入队
    }
    return vec;
}
```

#### （2）复杂度分析

- 时间复杂度为$O(n)$：所有节点被访问一次，使用$O(n)$时间，其中$n$为节点数量。
- 空间复杂度为$O(n)$：在最差情况下，即满二叉树时，遍历到最底层之前，队列中最多同时存在$(n+1)/2$个节点，占用$O(n)$空间。

### 7.2.2 前序、中序、后续遍历

前序、中序和后序遍历都属于**深度优先遍历（depth-first traversal）**，也称**深度优先搜索（depth-first search, DFS**），它体现了一种**“先走到尽头，再回溯继续”**的遍历方式。

深度优先遍历就像是绕着整棵二叉树的**外围“走”一圈**，在每个节点都会遇到三个位置，分别对应**前序遍历、中序遍历和后序遍历**。前序遍历在遇到**橙色圆**时访问节点；中序遍历在遇到**蓝色圆**时访问节点；后续遍历在遇到**紫色圆**时访问节点。

<img src="hellAlg.assets/image-20260514121620021.png" alt="image-20260514121620021" style="zoom: 67%;" />

#### （1）代码实现

深度优先搜索通常基于递归实现（[binary_tree_dfs.cpp](01_code_cpp\07_chapter_tree\binary_tree_dfs.cpp)）：

```c++
/* 前序遍历 */
void preOrder(TreeNode *root) {
    if (root == nullptr)
        return;
    // 访问优先级：根节点 -> 左子树 -> 右子树
    vec.push_back(root->val);
    preOrder(root->left);
    preOrder(root->right);
}

/* 中序遍历 */
void inOrder(TreeNode *root) {
    if (root == nullptr)
        return;
    // 访问优先级：左子树 -> 根节点 -> 右子树
    inOrder(root->left);
    vec.push_back(root->val);
    inOrder(root->right);
}

/* 后序遍历 */
void postOrder(TreeNode *root) {
    if (root == nullptr)
        return;
    // 访问优先级：左子树 -> 右子树 -> 根节点
    postOrder(root->left);
    postOrder(root->right);
    vec.push_back(root->val);
}
```

深度优先搜索，基于迭代的实现。通过一个要不要访问的标志控制，代码如下（[binary_tree_dfs_traversal.cpp](01_code_cpp\07_chapter_tree\binary_tree_dfs_traversal.cpp)）：

```c++
enum Order { PREORDER, INORDER, POSTORDER };

std::vector<int> traversal(TreeNode* root, Order order) {
    std::vector<int> result;
    if (!root) return result;
    
    std::stack<std::pair<TreeNode*, bool>> stk;
    stk.push({root, false});
    
    while (!stk.empty()) {
        auto [node, visited] = stk.top();
        stk.pop();
        
        if (!node) continue;
        
        if (visited) {
            result.push_back(node->val);
        } else {
            // 根据遍历顺序决定入栈顺序
            switch (order) {
                case PREORDER:  // 前序: 根→左→右
                    stk.push({node->right, false});
                    stk.push({node->left, false});
                    stk.push({node, true});
                    break;
                    
                case INORDER:   // 中序: 左→根→右
                    stk.push({node->right, false});
                    stk.push({node, true});
                    stk.push({node->left, false});
                    break;
                    
                case POSTORDER: // 后序: 左→右→根
                    stk.push({node, true});
                    stk.push({node->right, false});
                    stk.push({node->left, false});
                    break;
            }
        }
    }
    return result;
}
```

#### （2）复杂度分析

- **时间复杂度为$O(n)$**：所有节点被访问一次，使用$O(n)$时间。
- **空间复杂度为$O(n)$**：在最差情况下，即树退化为链表时，递归深度达到$n$，系统占用$O(n)$栈帧空间。



## 7.3 二叉树数组表示

### 7.3.1 表示完美二叉树

若某节点的索引为$i$，则该节点的左子节点索引为$2i+1$，右子节点索引为$2i+2$。

映射公式的角色相当于链表中的节点引用（指针）。

### 7.3.2 表示任意二叉树

我们可以考虑在层序遍历序列中显式地写出所有None。

```c++
 二叉树的数组表示 */
// 使用 int 最大值 INT_MAX 标记空位
vector<int> tree = {1, 2, 3, 4, INT_MAX, 6, 7, 8, 9, INT_MAX, INT_MAX, 12, INT_MAX, INT_MAX, 15};
```

完全二叉树非常适合使用数组来表示；None只出现在最底层且靠右的位置，因此所有None一定出现在层序遍历序列的末尾。

基于数组表示的二叉树，实现几个级别操作。代码如下（[array_binary_tree.cpp](01_code_cpp\07_chapter_tree\array_binary_tree.cpp)）：

- 给定某节点，获取它的值、左（右）子节点、父节点。
- 获取前序遍历、中序遍历、后序遍历、层序遍历序列。

```c++
/* 数组表示下的二叉树类 */
class ArrayBinaryTree
{
public:
    /* 构造方法 */
    ArrayBinaryTree(vector<int> arr)
    {
        tree = arr;
    }

    /* 列表容量 */
    int size()
    {
        return tree.size();
    }

    /* 获取索引为 i 节点的值 */
    int val(int i)
    {
        // 若索引越界，则返回 INT_MAX ，代表空位
        if (i < 0 || i >= size())
            return INT_MAX;
        return tree[i];
    }

    /* 获取索引为 i 节点的左子节点的索引 */
    int left(int i)
    {
        return 2 * i + 1;
    }

    /* 获取索引为 i 节点的右子节点的索引 */
    int right(int i)
    {
        return 2 * i + 2;
    }

    /* 获取索引为 i 节点的父节点的索引 */
    int parent(int i)
    {
        // 左叶子，index奇数，(i-1)/2
        // 右叶子，index偶数，(i-2)/2 = (i-1)/2，向下取整的原因
        return (i - 1) / 2;
    }

    /* 层序遍历 */
    vector<int> levelOrder()
    {
        vector<int> res;
        // 直接遍历数组
        for (int i = 0; i < size(); i++)
        {
            if (val(i) != INT_MAX)
                res.push_back(val(i));
        }
        return res;
    }

    /* 前序遍历 */
    vector<int> preOrder()
    {
        vector<int> res;
        dfs(0, "pre", res);
        return res;
    }

    /* 中序遍历 */
    vector<int> inOrder()
    {
        vector<int> res;
        dfs(0, "in", res);
        return res;
    }

    /* 后序遍历 */
    vector<int> postOrder()
    {
        vector<int> res;
        dfs(0, "post", res);
        return res;
    }

private:
    vector<int> tree;

    /* 深度优先遍历 */
    void dfs(int i, string order, vector<int> &res)
    {
        // 若为空位，则返回
        if (val(i) == INT_MAX)
            return;
        // 前序遍历
        if (order == "pre")
            res.push_back(val(i));
        dfs(left(i), order, res);
        // 中序遍历
        if (order == "in")
            res.push_back(val(i));
        dfs(right(i), order, res);
        // 后序遍历
        if (order == "post")
            res.push_back(val(i));
    }
};
```

### 7.3.3 优点与局限性

优点：

- 数组存储在连续的内存空间中，对缓存友好，访问与遍历速度较快。
- 不需要存储指针，比较节省空间。
- 允许随机访问节点。

缺点：

- 数组存储需要连续内存空间，不适合存储数据量过大的树。
- 增删节点需要通过数组插入与删除操作实现，效率较低。
- 当二叉树中存在大量 None 时，数组中包含的节点数据比重较低，空间利用率较低。



## 7.4 二叉搜索树

**二叉搜索树（binary search tree）**满足以下条件：

- 对于根节点，左子树中所有节点的值$\lt$根节点的值$\lt$右子树中所有节点的值。
- 任意节点的左、右子树也满足上面的条件。

### 7.4.1 二叉搜索树的操作

#### （1）查找节点

- 若`cur.val < num`，说明目标节点在`cur`的右子树中，因此执行`cur = cur.right`。
- 若`cur.val > num`，说明目标节点在`cur`的左子树中，因此执行`cur = cur.left`。
- 若`cur.val = num`，说明找到目标节点，跳出循环并返回该节点。

当二叉树平衡时，使用$O(\log n)$时间。代码如下（[binary_search_tree.cpp](01_code_cpp\07_chapter_tree\binary_search_tree.cpp)）：

```c++
    /* 查找节点 */
    TreeNode *search(int num) {
        TreeNode *cur = root;
        // 循环查找，越过叶节点后跳出
        while (cur != nullptr) {
            // 目标节点在 cur 的右子树中
            if (cur->val < num)
                cur = cur->right;
            // 目标节点在 cur 的左子树中
            else if (cur->val > num)
                cur = cur->left;
            // 找到目标节点，跳出循环
            else
                break;
        }
        // 返回目标节点
        return cur;
    }
```

#### （2）插入节点

- 查找插入位置：与查找操作相似，从根节点出发向下搜索，直到越过叶节点（遍历至 None ）时跳出循环。
- 在该位置插入节点：初始化节点`num`，将该节点置于`None`的位置。

注意：

- 二叉搜索树不允许存在重复节点
- 为了实现插入节点，我们需要借助节点pre

与查找节点相同，插入节点使用$O(\log n)$时间。代码如下（[binary_search_tree.cpp](01_code_cpp\07_chapter_tree\binary_search_tree.cpp)）：

```c++
/* 插入节点 */
    void insert(int num) {
        // 若树为空，则初始化根节点
        if (root == nullptr) {
            root = new TreeNode(num);
            return;
        }
        TreeNode *cur = root, *pre = nullptr;
        // 循环查找，越过叶节点后跳出
        while (cur != nullptr) {
            // 找到重复节点，直接返回
            if (cur->val == num)
                return;
            pre = cur;
            // 插入位置在 cur 的右子树中
            if (cur->val < num)
                cur = cur->right;
            // 插入位置在 cur 的左子树中
            else
                cur = cur->left;
        }
        // 插入节点
        TreeNode *node = new TreeNode(num);
        if (pre->val < num)
            pre->right = node;
        else
            pre->left = node;
    }
```

#### （3）删除节点

先在二叉树中查找到目标节点，再将其删除。删除后还要保持，二叉搜索树的性质。目标节点的子节点数有0、1、2三种情况。

- 当目标节点子节点数为0时，直接删除待删除节点。
- 当目标节点子节点书为1时，将待删除节点替换为其子节点即可。
- 当待删除节点的度为2时，待删除节点可以是右子树的最小节点或左子树的最大节点。
- 假设选择最小节点：
  - 找到待删除节点在“中序遍历序列”中的下一个节点，记为tmp。
  - 用tmp的值覆盖待删除节点的值，并在树中递归删除节点tmp。

删除节点操作同样使用$O(\log n)$时间，其中查找待删除节点需要$O(\log n)$时间，获取中序遍历后继节点需要$O(\log n)$时间。示例代码如下（[binary_search_tree.cpp](01_code_cpp\07_chapter_tree\binary_search_tree.cpp)）：

```c++
    /* 删除节点 */
    void remove(int num) {
        // 若树为空，直接提前返回
        if (root == nullptr)
            return;
        TreeNode *cur = root, *pre = nullptr;
        // 循环查找，越过叶节点后跳出
        while (cur != nullptr) {
            // 找到待删除节点，跳出循环
            if (cur->val == num)
                break;
            pre = cur;
            // 待删除节点在 cur 的右子树中
            if (cur->val < num)
                cur = cur->right;
            // 待删除节点在 cur 的左子树中
            else
                cur = cur->left;
        }
        // 若无待删除节点，则直接返回
        if (cur == nullptr)
            return;
        // 子节点数量 = 0 or 1
        if (cur->left == nullptr || cur->right == nullptr) {
            // 当子节点数量 = 0 / 1 时， child = nullptr / 该子节点
            TreeNode *child = cur->left != nullptr ? cur->left : cur->right;
            // 删除节点 cur
            if (cur != root) {
                if (pre->left == cur)
                    pre->left = child;
                else
                    pre->right = child;
            } else {
                // 若删除节点为根节点，则重新指定根节点
                root = child;
            }
            // 释放内存
            delete cur;
        }
        // 子节点数量 = 2
        else {
            // 获取中序遍历中 cur 的下一个节点
            TreeNode *tmp = cur->right;
            while (tmp->left != nullptr) {
                tmp = tmp->left;
            }
            int tmpVal = tmp->val;
            // 递归删除节点 tmp
            remove(tmp->val);
            // 用 tmp 覆盖 cur
            cur->val = tmpVal;
        }
    }
```

#### （4）中序遍历有序

二叉搜索树的中序遍历序列是升序的。

### 7.4.2 二叉搜索树的效率

数组与搜索树的效率对比：

|              | 无序数组 | 二叉搜索树  |
| :----------- | :------- | :---------- |
| **查找元素** | $O(n)$   | $O(\log n)$ |
| **插入元素** | $O(1)$   | $O(\log n)$ |
| **删除元素** | $O(n)$   | $O(\log n)$ |

退化成链表的二叉搜索树的时间复杂度也会退化为$O(n)$。

### 7.4.3 二叉搜索树常见应用

- 用作系统中的多级索引，实现高效的查找、插入、删除操作。
- 作为某些搜索算法的底层数据结构。
- 用于存储数据流，以保持其有序状态。



## 7.5 AVL树

在需要频繁进行增删查改操作的场景中，AVL 树能始终保持高效的数据操作性能，具有很好的应用价值。

### 7.5.1 AVL树常见术语

**AVL树**既是二叉搜索树，也是平衡二叉树，同时满足这两类二叉树的所有性质，因此是一种**平衡二叉搜索树（balanced binary search tree）**。

#### （1）节点高度

“节点高度”是指从该节点到它的最远叶节点的距离，即所经过的“边”的数量。需要特别注意的是，叶节点的高度为$0$，而空节点的高度为$-1$。代码如下（[avl_tree.cpp](01_code_cpp\07_chapter_tree\avl_tree.cpp)）。

```c++
/* AVL 树节点类 */
struct TreeNode
{
    int val{};         // 节点值
    int height = 0;    // 节点高度
    TreeNode *left{};  // 左子节点
    TreeNode *right{}; // 右子节点
    TreeNode() = default;
    explicit TreeNode(int x) : val(x) {}
};

    /* 更新节点高度 */
    void updateHeight(TreeNode *node)
    {
        // 节点高度等于最高子树高度 + 1
        node->height = max(height(node->left), height(node->right)) + 1;
    }

    /* 获取节点高度 */
    int height(TreeNode *node)
    {
        // 空节点高度为 -1 ，叶节点高度为 0
        return node == nullptr ? -1 : node->height;
    }
```

#### （2）节点平衡因子

**节点的平衡因子（balance factor）**定义为节点左子树的高度减去右子树的高度，同时规定空节点的平衡因子为$0$。代码如下（[avl_tree.cpp](01_code_cpp\07_chapter_tree\avl_tree.cpp)）：

```c++
    /* 获取平衡因子 */
    int balanceFactor(TreeNode *node)
    {
        // 空节点平衡因子为 0
        if (node == nullptr)
            return 0;
        // 节点平衡因子 = 左子树高度 - 右子树高度
        return height(node->left) - height(node->right);
    }
```



### 7.5.2 AVL树旋转

旋转操作既能保持“二叉搜索树”的性质，也能使树重新变为“平衡二叉树”。

我们将平衡因子绝对值$\gt 1$的节点称为“失衡节点”。

根据节点失衡情况的不同，旋转操作分为四种：右旋、左旋、先右旋后左旋、先左旋后右旋。下面详细介绍这些旋转操作。

#### （1）右旋

代码如下（[avl_tree.cpp](01_code_cpp\07_chapter_tree\avl_tree.cpp)）：

```c++
/* 右旋操作 */
TreeNode *rightRotate(TreeNode *node) 
{
    TreeNode *child = node->left;
    TreeNode *grandChild = child->right;
    // 以 child 为原点，将 node 向右旋转
    child->right = node;
    node->left = grandChild;
    // 更新节点高度
    updateHeight(node);
    updateHeight(child);
    // 返回旋转后子树的根节点
    return child;
}
```

#### （2）左旋

代码如下（[avl_tree.cpp](01_code_cpp\07_chapter_tree\avl_tree.cpp)）：

```c++
/* 左旋操作 */
TreeNode *leftRotate(TreeNode *node) 
{
    TreeNode *child = node->right;
    TreeNode *grandChild = child->left;
    // 以 child 为原点，将 node 向左旋转
    child->left = node;
    node->right = grandChild;
    // 更新节点高度
    updateHeight(node);
    updateHeight(child);
    // 返回旋转后子树的根节点
    return child;
}
```

#### （3）先左旋后右旋

先对child执行“左旋”，再对node执行“右旋”。

#### （4）先右旋后左旋

先对child执行“右旋”，再对node执行“左旋”。

#### （5）旋转的选择

AVL树的四种旋转情况：

<img src="hellAlg.assets/image-20260515163415117.png" alt="image-20260515163415117" style="zoom: 67%;" />

通过判断失衡节点的平衡因子以及子节点高度较高一侧子节点的平衡因子的正负号，来确定失衡节点属于哪种情况。

| 失衡节点的平衡因子 | 子节点的平衡因子 | 应采用的旋转方法 |
| :----------------- | :--------------- | :--------------- |
| $> 1$ （左偏树）   | $\ge 0$          | 右旋             |
| $> 1$ （左偏树）   | $< 0$            | 先左旋后右旋     |
| $< -1$ （右偏树）  | $\le 0$          | 左旋             |
| $< -1$ （右偏树）  | $> 0$            | 先右旋后左旋     |

将旋转操作封装成一个函数。代码如下（[avl_tree.cpp](01_code_cpp\07_chapter_tree\avl_tree.cpp)）：

```c++
/* 执行旋转操作，使该子树重新恢复平衡 */
TreeNode *rotate(TreeNode *node)
{
    // 获取节点 node 的平衡因子
    int _balanceFactor = balanceFactor(node);
    // 左偏树
    if (_balanceFactor > 1)
    {
        if (balanceFactor(node->left) >= 0)
        {
            // 右旋
            return rightRotate(node);
        }
        else
        {
            // 先左旋后右旋
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
    }
    // 右偏树
    if (_balanceFactor < -1)
    {
        if (balanceFactor(node->right) <= 0)
        {
            // 左旋
            return leftRotate(node);
        }
        else
        {
            // 先右旋后左旋
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
    }
    // 平衡树，无须旋转，直接返回
    return node;
}
```

### 7.5.3 AVL树常用操作

#### （1）插入节点

AVL树的节点插入操作与二叉搜索树在主体上类似。

从插入节点开始，自底向上执行旋转操作，使所有失衡节点恢复平衡。代码如下所示（[avl_tree.cpp](01_code_cpp\07_chapter_tree\avl_tree.cpp)）：

```c++
/* 插入节点 */
void insert(int val) 
{
    root = insertHelper(root, val);
}

/* 递归插入节点（辅助方法） */
TreeNode *insertHelper(TreeNode *node, int val) 
{
    if (node == nullptr)
        return new TreeNode(val);
    /* 1. 查找插入位置并插入节点 */
    if (val < node->val)
        node->left = insertHelper(node->left, val);
    else if (val > node->val)
        node->right = insertHelper(node->right, val);
    else
        return node;    // 重复节点不插入，直接返回
    updateHeight(node); // 更新节点高度
    /* 2. 执行旋转操作，使该子树重新恢复平衡 */
    node = rotate(node);
    // 返回子树的根节点
    return node;
}
```

#### （2）删除节点

先查找节点，按照子节点个数删除节点后，更新高度。并旋转。代码如下所示（[avl_tree.cpp](01_code_cpp\07_chapter_tree\avl_tree.cpp)）：

```c++
/* 删除节点 */
void remove(int val)
{
    root = removeHelper(root, val);
}

TreeNode *removeHelper(TreeNode *node, int val)
{
    if (node == nullptr)
        return nullptr;
    /* 1. 查找节点并删除 */
    if (val < node->val)
        node->left = removeHelper(node->left, val);
    else if (val > node->val)
        node->right = removeHelper(node->right, val);
    else
    {
        if (node->left == nullptr || node->right == nullptr)
        {
            TreeNode *child = node->left != nullptr ? node->left : node->right;
            // 子节点数量 = 0 ，直接删除 node 并返回
            if (child == nullptr)
            {
                delete node;
                return nullptr;
            }
            // 子节点数量 = 1 ，直接删除 node
            else
            {
                delete node;
                node = child;
            }
        }
        else
        {
            // 子节点数量 = 2 ，则将中序遍历的下个节点删除，并用该节点替换当前节点
            TreeNode *temp = node->right;
            while (temp->left != nullptr)
            {
                temp = temp->left;
            }
            int tempVal = temp->val;
            node->right = removeHelper(node->right, temp->val);
            node->val = tempVal;
        }
    }
    updateHeight(node); // 更新节点高度
    /* 2. 执行旋转操作，使该子树重新恢复平衡 */
    node = rotate(node);
    // 返回子树的根节点
    return node;
}
```

#### （3）查找节点

与二叉搜索树一样。

### 7.5.4 AVL 树典型应用

- 组织和存储大型数据，适用于高频查找、低频增删的场景。
- 用于构建数据库中的索引系统。
- 红黑树也是一种常见的平衡二叉搜索树。相较于 AVL 树，红黑树的平衡条件更宽松，插入与删除节点所需的旋转操作更少，节点增删操作的平均效率更高。





# 第8章 堆

## 8.1 堆

**堆（heap）**是一种满足特定条件的完全二叉树，主要可分为两种类型：

- **小顶堆（min heap）**：任意节点的值小于等于其子节点的值。
- **大顶堆（max heap）**：任意节点的值大于等于其子节点的值。

堆作为完全二叉树的一个特例，具有以下特性。

- 最底层节点靠左填充，其他层的节点都被填满。
- 我们将二叉树的根节点称为“堆顶”，将底层最靠右的节点称为“堆底”。
- 对于大顶堆（小顶堆），堆顶元素（根节点）的值是最大（最小）的。

### 8.1.1 堆的常用操作

堆通常用于实现优先队列，大顶堆相当于元素按从大到小的顺序出队的优先队列。

堆的操作效率：

| 方法名      | 描述                                         | 时间复杂度  |
| :---------- | :------------------------------------------- | :---------- |
| `push()`    | 元素入堆                                     | $O(\log n)$ |
| `pop()`     | 堆顶元素出堆                                 | $O(\log n)$ |
| `peek()`    | 访问堆顶元素（对于大/小顶堆分别为最大/小值） | $O(1)$      |
| `size()`    | 获取堆的元素数量                             | $O(1)$      |
| `isEmpty()` | 判断堆是否为空                               | $O(1)$      |

程语言提供的堆类（或优先队列类），代码如下（[heap.cpp](01_code_cpp\08_chapter_heap\heap.cpp)）：

```c++
/* 初始化堆 */
// 初始化小顶堆
priority_queue<int, vector<int>, greater<int>> minHeap;
// 初始化大顶堆
priority_queue<int, vector<int>, less<int>> maxHeap;

/* 元素入堆 */
maxHeap.push(1);
maxHeap.push(3);
maxHeap.push(2);
maxHeap.push(5);
maxHeap.push(4);

/* 获取堆顶元素 */
int peek = maxHeap.top(); // 5

/* 堆顶元素出堆 */
// 出堆元素会形成一个从大到小的序列
maxHeap.pop(); // 5
maxHeap.pop(); // 4
maxHeap.pop(); // 3
maxHeap.pop(); // 2
maxHeap.pop(); // 1

/* 获取堆大小 */
int size = maxHeap.size();

/* 判断堆是否为空 */
bool isEmpty = maxHeap.empty();
```

### 8.2.1 堆的实现

下文实现的是大顶堆。

#### （1）堆的存储与表示

堆正是一种完全二叉树，将采用数组来存储堆。

节点指针通过索引映射公式来实现。

给定索引$i$，其左子节点的索引为$2i+1$，右子节点的索引为$2i+2$，父节点的索引为$(i-1)/2$（向下整除）。当索引越界时，表示空节点或节点不存在。代码如下（[my_heap.cpp](01_code_cpp\08_chapter_heap\my_heap.cpp)）:

```c++
/* 获取左子节点的索引 */
int left(int i) 
{
    return 2 * i + 1;
}

/* 获取右子节点的索引 */
int right(int i) 
{
    return 2 * i + 2;
}

/* 获取父节点的索引 */
int parent(int i) 
{
    return (i - 1) / 2; // 向下整除
}
```

#### （2）访问堆顶元素

堆顶元素即为二叉树的根节点，也就是列表的首个元素。代码如下（[my_heap.cpp](01_code_cpp\08_chapter_heap\my_heap.cpp)）:

```c++
/* 访问堆顶元素 */
int peek()
{
    return maxHeap[0];
}
```

#### （3）元素入堆

**堆化（heapify）**是修复从插入节点到根节点的路径上的各个节点

元素加到最后，然后堆化。

设节点总数为$n$，则树的高度为$O(\log n)$。由此可知，堆化操作的循环轮数最多为$O(\log n)$元素，入堆操作的时间复杂度为$O(\log n)$。代码如下（[my_heap.cpp](01_code_cpp\08_chapter_heap\my_heap.cpp)）:

```c++
/* 元素入堆 */
void push(int val)
{
    // 添加节点
    maxHeap.push_back(val);
    // 从底至顶堆化
    siftUp(size() - 1);
}
/* 从节点 i 开始，从底至顶堆化 */
void siftUp(int i)
{
    while (true)
    {
        // 获取节点 i 的父节点
        int p = parent(i);
        // 当“越过根节点”或“节点无须修复”时，结束堆化
        if (p < 0 || maxHeap[i] <= maxHeap[p])
            break;
        // 交换两节点
        swap(maxHeap[i], maxHeap[p]);
        // 循环向上堆化
        i = p;
    }
}
```

#### （4）堆顶元素出堆

操作步骤：

- 交换堆顶元素与堆底元素（交换根节点与最右叶节点）。
- 将堆底从列表中删除。
- 从顶至底执行堆化，即从堆顶节点开始，数值比子节点小就交换。

堆顶元素出堆操作的时间复杂度也为$O(\log n)$。代码如下（[my_heap.cpp](01_code_cpp\08_chapter_heap\my_heap.cpp)）:

```c++
/* 元素出堆 */
void pop()
{
    // 判空处理
    if (isEmpty())
    {
        throw out_of_range("堆为空");
    }
    // 交换根节点与最右叶节点（交换首元素与尾元素）
    swap(maxHeap[0], maxHeap[size() - 1]);
    // 删除节点
    maxHeap.pop_back();
    // 从顶至底堆化
    siftDown(0);
}
/* 从节点 i 开始，从顶至底堆化 */
void siftDown(int i)
{
    while (true)
    {
        // 判断节点 i, l, r 中值最大的节点，记为 ma
        int l = left(i), r = right(i), ma = i;
        if (l < size() && maxHeap[l] > maxHeap[ma])
            ma = l;
        if (r < size() && maxHeap[r] > maxHeap[ma])
            ma = r;
        // 若节点 i 最大或索引 l, r 越界，则无须继续堆化，跳出
        if (ma == i)
            break;
        swap(maxHeap[i], maxHeap[ma]);
        // 循环向下堆化
        i = ma;
    }
}
```

### 8.1.3 堆的常见应用

- 优先队列
- 堆排序：给定一组数据，我们可以用它们建立一个堆，然后不断地执行元素出堆操作，从而得到有序数据。
- 获取最大的$k$个元素



## 8.2 建堆操作

### 8.2.1 借助入堆操作实现

堆“自上而下”构建的：

- 创建一个空堆
- 依次对每个元素执行“入堆操作”：将元素添加至堆的尾部，再对该元素执行“从底至顶”堆化。
- 每当一个元素入堆，堆的长度就加一。

设元素数量为$n$，每个元素的入堆操作使用$O(\log n)$时间，因此该建堆方法的时间复杂度为$O(\log n)$。

### 8.2.2 通过遍历堆化实现

堆“自下而上”构建：

- 所有元素原封不动地添加到堆中。
- 倒序遍历堆（层序遍历的倒序），依次对每个非叶节点执行“从顶至底堆化”。

每当堆化一个节点后，以该节点为根节点的子树就形成一个合法的子堆。

选择倒序遍历是因为保证当前节点之下的子树已经是合法的子堆，这样堆化当前节点才是有效的。

由于叶节点没有子节点，因此它们天然就是合法的子堆，无须堆化。

代码如下（[my_heap.cpp](01_code_cpp\08_chapter_heap\my_heap.cpp)）:

```c++
/* 构造方法，根据输入列表建堆 */
MaxHeap(vector<int> nums)
{
    // 将列表元素原封不动添加进堆
    maxHeap = nums;
    // 堆化除叶节点以外的其他所有节点
    for (int i = parent(size() - 1); i >= 0; i--)
    {
        siftDown(i);
    }
}
```

### 8.2.3 复杂度分析

我们可以对各层的“节点数量$\times$节点高度”求和，得到所有节点的堆化迭代次数的总和。

| 节点高度(即堆化最大迭代次数) | 单层节点数量 |
| :--------------------------: | :----------: |
|              h               |    $2^0$     |
|             h-1              |    $2^1$     |
|             h-2              |    $2^2$     |
|             h-3              |    $2^3$     |
|           $\vdots$           |   $\vdots$   |
|              1               |  $2^{h-1}$   |
|              0               |    $2^h$     |

$$
T(h) = 2^0h + 2^1(h-1) + 2^2(h-2) + \cdots + 2^{(h-1)} \times 1
$$

先将$T(n)$乘以$2$，得到：
$$
2T(h) = 2^1h + 2^2(h-1) + 2^3(h-2) + \cdots + 2^h \times 1
$$
$2T(h)$和$T(n)$错位相减，可得：
$$
T(h) = -2^0h + 2^1 + 2^2 + \cdots + 2^{h-1} + 2^h
$$
等比数列求和：
$$
\begin{align*}
T(h) &= 2\frac{1 - 2^h}{1 - 2} - h \\
     &= 2^{h+1} - h - 2 \\
     &= O(2^h)
\end{align*}
$$
进一步，高度为$h$的完美二叉树的节点数量为$n=2^{h+1}-1$，易得复杂度为$O(2^h)=O(n)$。以上推算表明，输入列表并建堆的时间复杂度为$O(n)$，非常高效。



## 8.3 Top-k问题

> 问题：
>
> 给定一个长度为 的无序数组`nums`，请返回数组中最大的k个元素。

### 8.3.1 方法一：遍历选择

$k$轮遍历，分别在每轮中提取第$1$、$2$、$\dots $、$k$大的元素，时间复杂度为 $O(kn)$。

此方法只适用于$k \ll n$的情况，因为当 $k$ 与 $n$ 比较接近时，其时间复杂度趋向于 $O(n^2)$，非常耗时。

当 $k = n$ 时，我们可以得到完整的有序序列，此时等价于“选择排序”算法。

### 8.3.2 方法二：排序

先对数组`nums`进行排序，再返回最右边的$k$个元素，时间复杂度为 $O(n \log n)$。

该方法“超额”完成任务了，因为我们只需找出最大的$k$个元素即可，而不需要排序其他元素。

### 8.3.3 方法三：堆

算法流程：

- 初始化一个小顶堆
- 先将数组的前$k$个元素依次入堆。
- 从第$k+1$个元素开始，若当前元素大于堆顶元素，则将堆顶元素出堆，并将当前元素入堆。
- 遍历完成后，堆中保存的就是最大的$k$个元素。

示例代码如下（[top_k.cpp](01_code_cpp\07_chapter_tree\top_k.cpp)）：

```c++
/* 基于堆查找数组中最大的 k 个元素 */
priority_queue<int, vector<int>, greater<int>> topKHeap(vector<int> &nums, int k) {
    // 初始化小顶堆
    priority_queue<int, vector<int>, greater<int>> heap;
    // 将数组的前 k 个元素入堆
    for (int i = 0; i < k; i++) {
        heap.push(nums[i]);
    }
    // 从第 k+1 个元素开始，保持堆的长度为 k
    for (int i = k; i < nums.size(); i++) {
        // 若当前元素大于堆顶元素，则将堆顶元素出堆、当前元素入堆
        if (nums[i] > heap.top()) {
            heap.pop();
            heap.push(nums[i]);
        }
    }
    return heap;
}
```





# 第9章 图

## 9.1 图

**图（graph）**是一种非线性数据结构，由**顶点（vertex）**和**边（edge）**组成。我们可以将图$G$抽象d地表示为一组顶点$V$和一组边$E$和的集合。以下示例展示了一个包含 5 个顶点和 7 条边的图。
$$
\begin{align*}
V &= \{1, 2, 3, 4, 5\} \\
E &= \{(1, 2), (1, 3), (1, 5), (2, 3), (2, 4), (2, 5), (4, 5)\} \\
G &= \{V, E\}
\end{align*}
$$
如果将顶点看作节点，将边看作连接各个节点的引用（指针），我们就可以将图看作一种从链表拓展而来的数据结构。

相较于**线性关系**（链表）和分治关系（树），**网络关系**（图）的自由度更高，因而更为复杂。

### 9.1.1 图的常见类型与术语

根据边是否具有方向，可分为**无向图（undirected graph）**和**有向图（directed graph）**

- 在无向图中，边表示两顶点之间的“双向”连接关系。
- 在有向图中，边具有方向性，两个方向相互独立。

根据所有顶点是否连通，可分为**连通图（connected graph）**和**非连通图（disconnected graph）**

- 对于连通图，从某个顶点出发，可以到达其余任意顶点。
- 对于非连通图，从某个顶点出发，至少有一个顶点无法到达。

**有权图（weighted graph）**是边添加“权重”变量。

图数据结构包含以下常用术语：

- **邻接（adjacency）**：当两顶点之间存在边相连时，称这两顶点“邻接”。
- **路径（path）**：从顶点 A 到顶点 B 经过的边构成的序列被称为从 A 到 B 的“路径”。
- **度（degree）**：一个顶点拥有的边数。对于有向图
  - **入度（in-degree）**表示有多少条边指向该顶点
  - **出度（out-degree）**表示有多少条边从该顶点指出

### 9.1.2 图的表示

#### （1）邻接矩阵

设图的顶点数量为$n$，**邻接矩阵（adjacency matrix）**使用一个$n \times n$大小的矩阵来表示图，每一行（列）代表一个顶点，矩阵元素代表边，用$1$或$0$表示两个顶点之间是否存在边。

邻接矩阵具有以下特性。

- 对于简单图，顶点无法与自己相连，对角线元素无意义。
- 对于无向图，两个方向的边等价，此时邻接矩阵关于主对角线对称。
- 将邻接矩阵的元素从$0$和$1$替换为权重，则可表示有权图。

使用邻接矩阵表示图时，我们可以直接访问矩阵元素以获取边，因此增删查改操作的效率很高，时间复杂度均为$O(1)$。然而，矩阵的空间复杂度为$O(n^2)$，内存占用较多。

#### （2）邻接表

**邻接表（adjacency list）**使用$n$个链表来表示图，链表节点表示顶点。

第$i$个链表对应顶点$i$，其中存储了该顶点的所有邻接顶点（与该顶点相连的顶点）。

邻接表仅存储实际存在的边，更加节省空间。然而，在邻接表中需要通过遍历链表来查找边，因此其时间效率不如邻接矩阵。

**邻接表结构与哈希表中的“链式地址”非常相似，因此我们也可以采用类似的方法来优化效率**。

- 当链表较长时，可以将链表转化为 AVL 树或红黑树
- 把顶点链表转换为哈希表

### 9.1.3 图的常见应用

|          | 顶点 | 边                   | 图计算问题   |
| :------: | :--- | :------------------- | :----------- |
| 社交网络 | 用户 | 好友关系             | 潜在好友推荐 |
| 地铁线路 | 站点 | 站点间的连通性       | 最短路线推荐 |
|  太阳系  | 星体 | 星体间的万有引力作用 | 行星轨道计算 |



## 9.2 图的基础操作

图的基础操作可分为对“边”的操作和对“顶点”的操作。

### 9.2.1 基于邻接矩阵的实现

给定一个顶点数量为$n$的无向图：

- **添加或删除边**：直接在邻接矩阵中修改指定的边即可，使用时间$O(1)$。无向图需要同时更新两个方向的边。
- **添加顶点**：在邻接矩阵的尾部添加一行一列，并全部填$0$即可，使用$O(n)$时间。
- **删除顶点**：在邻接矩阵中删除一行一列。最差情况删除第一个行第一列，从而使用$o(n^2)$时间。
- **初始化**：$n$个顶点，初始化长度为$n$的顶点l列表`vertices`，使用$O(n)$时间；初始化$n \times n$大小的邻接矩阵`adjMat`，使用$O(n)$时间。

代码如下（[graph_adjacency_matrix.cpp](01_code_cpp\09_chapter_graph\graph_adjacency_matrix.cpp)）：

```c++
/* 基于邻接矩阵实现的无向图类 */
class GraphAdjMat
{
    vector<int> vertices;       // 顶点列表，元素代表“顶点值”，索引代表“顶点索引”
    vector<vector<int>> adjMat; // 邻接矩阵，行列索引对应“顶点索引”

public:
    /* 构造方法 */
    GraphAdjMat(const vector<int> &vertices, const vector<vector<int>> &edges)
    {
        // 添加顶点
        for (int val : vertices)
        {
            addVertex(val);
        }
        // 添加边
        // 请注意，edges 元素代表顶点索引，即对应 vertices 元素索引
        for (const vector<int> &edge : edges)
        {
            addEdge(edge[0], edge[1]);
        }
    }

    /* 获取顶点数量 */
    int size() const
    {
        return vertices.size();
    }

    /* 添加顶点 */
    void addVertex(int val)
    {
        int n = size();
        // 向顶点列表中添加新顶点的值
        vertices.push_back(val);
        // 在邻接矩阵中添加一行
        adjMat.emplace_back(vector<int>(n, 0));
        // 在邻接矩阵中添加一列
        for (vector<int> &row : adjMat)
        {
            row.push_back(0);
        }
    }

    /* 删除顶点 */
    void removeVertex(int index)
    {
        if (index >= size())
        {
            throw out_of_range("顶点不存在");
        }
        // 在顶点列表中移除索引 index 的顶点
        vertices.erase(vertices.begin() + index);
        // 在邻接矩阵中删除索引 index 的行
        adjMat.erase(adjMat.begin() + index);
        // 在邻接矩阵中删除索引 index 的列
        for (vector<int> &row : adjMat)
        {
            row.erase(row.begin() + index);
        }
    }

    /* 添加边 */
    // 参数 i, j 对应 vertices 元素索引
    void addEdge(int i, int j)
    {
        // 索引越界与相等处理
        if (i < 0 || j < 0 || i >= size() || j >= size() || i == j)
        {
            throw out_of_range("顶点不存在");
        }
        // 在无向图中，邻接矩阵关于主对角线对称，即满足 (i, j) == (j, i)
        adjMat[i][j] = 1;
        adjMat[j][i] = 1;
    }

    /* 删除边 */
    // 参数 i, j 对应 vertices 元素索引
    void removeEdge(int i, int j)
    {
        // 索引越界与相等处理
        if (i < 0 || j < 0 || i >= size() || j >= size() || i == j)
        {
            throw out_of_range("顶点不存在");
        }
        adjMat[i][j] = 0;
        adjMat[j][i] = 0;
    }

    /* 打印邻接矩阵 */
    void print()
    {
        cout << "顶点列表 = ";
        printVector(vertices);
        cout << "邻接矩阵 =" << endl;
        printVectorMatrix(adjMat);
    }
};
```

### 9.2.2 基于邻接表的实现

设无向图的顶点总数为$n$、边总数为$m$，各种操作：

- **添加边**：在顶点对应链表的末尾添加边即可，使用$O(1)$时间。因为是无向图，所以需要同时添加两个方向的边。
- **删除边**：在顶点对应链表中查找并删除指定边，使用$O(m)$时间。在无向图中，需要同时删除两个方向的边。
- **添加顶点**：在邻接表中添加一个链表，并将新增顶点作为链表头节点，使用$O(1)$时间。
- **删除顶点**：需遍历整个邻接表，删除包含指定顶点的所有边，使用$O(n+m)$时间。
- **初始化**：在邻接表中创建$n$个顶点和$2m$条边，使用$O(n+m)$时间。

邻接表的代码实现，代码如下（[]()）：

- 为了方便添加与删除顶点，以及简化代码，我们使用列表（动态数组）来代替链表。
- 使用哈希表来存储邻接表，`key` 为顶点实例，`value` 为该顶点的邻接顶点列表（链表）。
- 邻接表中使用 `Vertex` 类来表示顶点，不需要使用列表索引来区分不同顶点。

```c++
/* 顶点类 */
struct Vertex
{
    int val;
    Vertex(int x) : val(x) {}
};
/* 基于邻接表实现的无向图类 */
class GraphAdjList
{
public:
    // 邻接表，key：顶点，value：该顶点的所有邻接顶点
    unordered_map<Vertex *, vector<Vertex *>> adjList;

    /* 在 vector 中删除指定节点 */
    void remove(vector<Vertex *> &vec, Vertex *vet)
    {
        for (int i = 0; i < vec.size(); i++)
        {
            if (vec[i] == vet)
            {
                vec.erase(vec.begin() + i);
                break;
            }
        }
    }

    /* 构造方法 */
    GraphAdjList(const vector<vector<Vertex *>> &edges)
    {
        // 添加所有顶点和边
        for (const vector<Vertex *> &edge : edges)
        {
            addVertex(edge[0]);
            addVertex(edge[1]);
            addEdge(edge[0], edge[1]);
        }
    }

    /* 获取顶点数量 */
    int size()
    {
        return adjList.size();
    }

    /* 添加边 */
    void addEdge(Vertex *vet1, Vertex *vet2)
    {
        if (!adjList.count(vet1) || !adjList.count(vet2) || vet1 == vet2)
            throw invalid_argument("不存在顶点");
        // 添加边 vet1 - vet2
        adjList[vet1].push_back(vet2);
        adjList[vet2].push_back(vet1);
    }

    /* 删除边 */
    void removeEdge(Vertex *vet1, Vertex *vet2)
    {
        if (!adjList.count(vet1) || !adjList.count(vet2) || vet1 == vet2)
            throw invalid_argument("不存在顶点");
        // 删除边 vet1 - vet2
        remove(adjList[vet1], vet2);
        remove(adjList[vet2], vet1);
    }

    /* 添加顶点 */
    void addVertex(Vertex *vet)
    {
        if (adjList.count(vet))
            return;
        // 在邻接表中添加一个新链表
        adjList[vet] = vector<Vertex *>();
    }

    /* 删除顶点 */
    void removeVertex(Vertex *vet)
    {
        if (!adjList.count(vet))
            throw invalid_argument("不存在顶点");
        // 在邻接表中删除顶点 vet 对应的链表
        adjList.erase(vet);
        // 遍历其他顶点的链表，删除所有包含 vet 的边
        for (auto &adj : adjList)
        {
            remove(adj.second, vet);
        }
    }

    /* 打印邻接表 */
    void print()
    {
        cout << "邻接表 =" << endl;
        for (auto &adj : adjList)
        {
            const auto &key = adj.first;
            const auto &vec = adj.second;
            cout << key->val << ": ";
            printVector(vetsToVals(vec));
        }
    }
};
```

### 9.2.3 效率对比

邻接矩阵与邻接表对比。邻接表（链表）对应本文实现，而邻接表（哈希表）专指将所有链表替换为哈希表后的实现。

|                  | 邻接矩阵 | 邻接表（链表） | 邻接表（哈希表） |
| :--------------: | :------- | :------------- | :--------------- |
| **判断是否邻接** | $O(1)$   | $O(n)$         | $O(1)$           |
|    **添加边**    | $O(1)$   | $O(1)$         | $O(1)$           |
|    **删除边**    | $O(1)$   | $O(n)$         | $O(1)$           |
|   **添加顶点**   | $O(n)$   | $O(1)$         | $O(1)$           |
|   **删除顶点**   | $O(n^2)$ | $O(n+m)$       | $O(n)$           |
| **内存空间占用** | $O(n^2)$ | $O(n+m)$       | $O(n+m)$         |



## 9.3 图的遍历

树代表的是“一对多”的关系，而图则具有更高的自由度，可以表示任意的“多对多”关系。

树的遍历操作也是图的遍历操作的一种特例。

图的遍历方式也可分为两种：**广度优先遍历**和**深度优先遍历**。

### 9.3.1 广度优先遍历

广度优先遍历是一种由近及远的遍历方式，从某个节点出发，始终优先访问距离最近的顶点，并一层层向外扩张。

#### （1）算法实现

BFS 通常借助队列来实现，代码如下所示。队列具有“先入先出”的性质，这与 BFS 的“由近及远”的思想异曲同工。

- 将遍历起始顶点 `startVet` 加入队列，并开启循环。
- 在循环的每轮迭代中，弹出队首顶点并记录访问，然后将该顶点的所有邻接顶点加入到队列尾部。
- 循环上一个步骤 ，直到所有顶点被访问完毕后结束。

广度优先遍历的序列不唯一。广度优先遍历只要求按“由近及远”的顺序遍历，而多个相同距离的顶点的遍历顺序允许被任意打乱。

代码如下（[graph_bfs.cpp](01_code_cpp\09_chapter_graph\graph_bfs.cpp)）：

```c++
/* 广度优先遍历 */
// 使用邻接表来表示图，以便获取指定顶点的所有邻接顶点
vector<Vertex *> graphBFS(GraphAdjList &graph, Vertex *startVet) {
    // 顶点遍历序列
    vector<Vertex *> res;
    // 哈希集合，用于记录已被访问过的顶点
    unordered_set<Vertex *> visited = {startVet};
    // 队列用于实现 BFS
    queue<Vertex *> que;
    que.push(startVet);
    // 以顶点 vet 为起点，循环直至访问完所有顶点
    while (!que.empty()) {
        Vertex *vet = que.front();
        que.pop();          // 队首顶点出队
        res.push_back(vet); // 记录访问顶点
        // 遍历该顶点的所有邻接顶点
        for (auto adjVet : graph.adjList[vet]) {
            if (visited.count(adjVet))
                continue;            // 跳过已被访问的顶点
            que.push(adjVet);        // 只入队未访问的顶点
            visited.emplace(adjVet); // 标记该顶点已被访问
        }
    }
    // 返回顶点遍历序列
    return res;
}
```

#### （2）复杂度分析

**时间复杂度**：所有顶点都会入队并出队一次，使用$O(\left| V\right|)$时间；在遍历邻接顶点的过程中，由于是无向图，因此所有边都会被访问$2$次，使用$O(2 \left| E\right|)$时间；总体使用$O(\left| V\right|+\left| E\right|)$时间。

**空间复杂度**：列表 `res` ，哈希集合 `visited` ，队列 `que` 中的顶点数量最多为$\left| V\right|$，使用$\left| V\right|$空间。

### 9.3.2 深度优先遍历

深度优先遍历是一种优先走到底、无路可走再回头的遍历方式。

#### （1）算法实现

这种“走到尽头再返回”的算法范式通常基于递归来实现；借助一个哈希集合 `visited` 来记录已被访问的顶点，以避免重复访问顶点。

深度优先遍历序列的顺序也不是唯一的。以树的遍历为例，“根左右”、“左根右”、“左右根”分别对应前序、中序、后序遍历，它们展示了三种遍历优先级，然而这三者都属于深度优先遍历。

代码如下（[graph_dfs.cpp](01_code_cpp\09_chapter_graph\graph_dfs.cpp)）：

```c++
/* 深度优先遍历辅助函数 */
void dfs(GraphAdjList &graph, unordered_set<Vertex *> &visited, vector<Vertex *> &res, Vertex *vet)
{
    res.push_back(vet);   // 记录访问顶点
    visited.emplace(vet); // 标记该顶点已被访问
    // 遍历该顶点的所有邻接顶点
    for (Vertex *adjVet : graph.adjList[vet])
    {
        if (visited.count(adjVet))
            continue; // 跳过已被访问的顶点
        // 递归访问邻接顶点
        dfs(graph, visited, res, adjVet);
    }
}

/* 深度优先遍历 */
// 使用邻接表来表示图，以便获取指定顶点的所有邻接顶点
vector<Vertex *> graphDFS(GraphAdjList &graph, Vertex *startVet)
{
    // 顶点遍历序列
    vector<Vertex *> res;
    // 哈希集合，用于记录已被访问过的顶点
    unordered_set<Vertex *> visited;
    dfs(graph, visited, res, startVet);
    return res;
}
```

#### （2）复杂度分析

**时间复杂度**：所有顶点都会入队并出队一次，使用$O(\left| V\right|)$时间；在遍历邻接顶点的过程中，由于是无向图，因此所有边都会被访问$2$次，使用$O(2 \left| E\right|)$时间；总体使用$O(\left| V\right|+\left| E\right|)$时间。

**空间复杂度**：列表 `res` ，哈希集合 `visited` ，队列 `que` 中的顶点数量最多为$\left| V\right|$，使用$\left| V\right|$空间。





# 第10章 搜索

## 10.1 二分查找

**二分查找（binary search）**是一种基于分治策略的高效搜索算法。它利用数据的有序性，每轮缩小一半搜索范围，直至找到目标元素或搜索区间为空为止。

> 问题：
>
> 给定一个长度为 的数组 `nums` ，元素按从小到大的顺序排列且不重复。请查找并返回元素 `target` 在该数组中的索引。若数组不包含该元素，则返回 。

### 10.1.1 区间表示方法

计算步骤（双闭区间）：

- 先初始化指针$i=0$和$j=n-1$，分别指向数组首元素和尾元素，代表搜索区间$[0,1]$。
- 计算中点索引$m = \lfloor {(i + j) / 2} \rfloor$
- 判断 `nums[m]` 和 `target` 的大小关系，分为以下三种情况：
  - 当 `nums[m] < target` 时，说明 `target` 在区间$[m + 1, j]$中，因此执行$i=m+1$ 。
  - 当 `nums[m] > target` 时，说明 `target` 在区间$[i, m - 1]$中，因此执行$j=m-1$。
  - 当 `nums[m] = target` 时，说明找到 `target` ，因此返回索引$m$。

$i$和$j$是int类型数值，$i+j$有可能超出取值范围，通常采用公式$m = \lfloor {i + (j - i) / 2} \rfloor$。

代码如下（[binary_search.cpp](01_code_cpp\10_chapter_searching\binary_search.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 二分查找（双闭区间） */
int binarySearch(vector<int> &nums, int target) {
    // 初始化双闭区间 [0, n-1] ，即 i, j 分别指向数组首元素、尾元素
    int i = 0, j = nums.size() - 1;
    // 循环，当搜索区间为空时跳出（当 i > j 时为空）
    while (i <= j) {
        int m = i + (j - i) / 2; // 计算中点索引 m
        if (nums[m] < target)    // 此情况说明 target 在区间 [m+1, j] 中
            i = m + 1;
        else if (nums[m] > target) // 此情况说明 target 在区间 [i, m-1] 中
            j = m - 1;
        else // 找到目标元素，返回其索引
            return m;
    }
    // 未找到目标元素，返回 -1
    return -1;
}

/* 二分查找（左闭右开区间） */
int binarySearchLCRO(vector<int> &nums, int target) {
    // 初始化左闭右开区间 [0, n) ，即 i, j 分别指向数组首元素、尾元素+1
    int i = 0, j = nums.size();
    // 循环，当搜索区间为空时跳出（当 i = j 时为空）
    while (i < j) {
        int m = i + (j - i) / 2; // 计算中点索引 m
        if (nums[m] < target)    // 此情况说明 target 在区间 [m+1, j) 中
            i = m + 1;
        else if (nums[m] > target) // 此情况说明 target 在区间 [i, m) 中
            j = m;
        else // 找到目标元素，返回其索引
            return m;
    }
    // 未找到目标元素，返回 -1
    return -1;
}

/* Driver Code */
int main() {
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    int target = 6;
    vector<int> nums = {1, 3, 6, 8, 12, 15, 23, 26, 31, 35};

    /* 二分查找（双闭区间） */
    int index = binarySearch(nums, target);
    cout << "目标元素 6 的索引 = " << index << endl;

    /* 二分查找（左闭右开区间） */
    index = binarySearchLCRO(nums, target);
    cout << "目标元素 6 的索引 = " << index << endl;

    return 0;
}

```

双闭区间和左闭右开区间比较：

| 特性             | 左闭右闭区间 [i, j]  | 左闭右开区间 [i, j) |
| :--------------- | :------------------- | :------------------ |
| **搜索区间**     | 双闭区间 [i, j]      | 左闭右开区间 [i, j) |
| **初始化指针**   | i = 0, j = n - 1     | i = 0, j = n        |
| **循环终止条件** | i > j                | i ≥ j               |
| **缩小区间操作** | i = m + 1, j = m - 1 | i = m + 1, j = m    |

### 10.1.2 复杂度分析

- **时间复杂度为$O(\log n)$**：在二分循环中，区间每轮缩小一半，因此循环次数为$\log_2 n$。
- **空间复杂度为$O(1)$**：指针 和 使用常数大小空间。

### 10.1.3 优点与局限性

优点：

- 二分查找的时间效率高。
- 二分查找无须额外空间。

缺点：

- 二分查找仅适用于有序数据。
- 二分查找仅适用于数组。
- 小数据量下，线性查找性能更佳。



## 10.2 二分查找插入点

### 10.2.1 无重复元素的情况

> 问题：
>
> 给定一个长度为 的有序数组 `nums` 和一个元素 `target` ，数组不存在重复元素。现将 `target` 插入数组 `nums` 中，并保持其有序性。若数组中已存在元素 `target` ，则插入到其左方。请返回插入后 `target` 在数组中的索引。

复用上一节的二分查找代码。

当数组中包含 `target` 时，

- 目要求将 `target` 插入到相等元素的左边，这意味着新插入的 `target` 替换了原来 `target` 的位置。
- 也就是说，**当数组包含 `target` 时，插入点的索引就是该 `target` 的索引**。

当数组中不存在 `target` 时，

- 二分查找过程：

  - 当 `nums[m] < target` 时$i$移动，这意味着指针$i$在向大于等于 `target` 的元素靠近。

  - 当 `nums[m] > target` 时$j$移动，这意味着指针$j$在向小于等于 `target` 的元素靠近。

- 二分结束时一定有：
  - $i$指向首个大于 `target` 的元素
  - $j$指向首个小于 `target` 的元素
  - **当数组不包含 `target` 时，插入索引为**$i$。

当$i=j$时，需要确定$i$是小于`target`还是大于`target`。

- 如果最后挪动的是$j$，$j+1$比`target`要大，$j=i$比`target`要小，所以插入在$j+1$的位置。
- 如果最后挪动的是$i$，$i-1$比`target`要小，$i=j$比`target`要大，所以插入在$i$的位置。

代码如下（[binary_search_insertion.cpp](01_code_cpp\10_chapter_searching\binary_search_insertion.cpp)）：

```c++
/* 二分查找插入点（无重复元素） */
int binarySearchInsertionSimple(vector<int> &nums, int target) 
{
    int i = 0, j = nums.size() - 1; // 初始化双闭区间 [0, n-1]
    while (i <= j) {                // 这个等号非常重要，与搜索的差别，相等表示当前序列中就一个元素。
        int m = i + (j - i) / 2;    // 计算中点索引 m
        if (nums[m] < target) {
            i = m + 1;              // target 在区间 [m+1, j] 中
        } else if (nums[m] > target) {
            j = m - 1;              // target 在区间 [i, m-1] 中
        } else {
            return m;               // 找到 target ，返回插入点 m
        }
    }
    // 未找到 target ，返回插入点 i
    return i;
}
```

### 10.2.2 存在重复元素的情况

> 问题：
>
> 在上一题的基础上，规定数组可能包含重复元素，其余不变。

假设数组中存在多个 `target` ，则普通二分查找只能返回其中一个 `target` 的索引，**而无法确定该元素的左边和右边还有多少 `target`**。

方法一：缺点是需要线性查找，时间复杂度为$O(n)$

- 二分查找到`target`，记为$k$。
- 从$k$开始向左线性查找。

方法二：拓展二分查找代码

- 当 `nums[m] < target` 或 `nums[m] > target` 时，说明还没有找到 `target` ，因此采用普通二分查找的缩小区间操作，**从而使指针$i$和$j$向 `target` 靠近**。
- 当 `nums[m] == target` 时，说明小于 `target` 的元素在区间$[i,m-1]$中，因此采用$j=m-1$来缩小区间，**从而使指针$j$向小于 `target` 的元素靠近**。
- 循环完成后，$i$指向最左边的 `target` ，$j$指向首个小于 `target` 的元素，**因此索引$i$就是插入点**。

代码如下（[binary_search_insertion.cpp](01_code_cpp\10_chapter_searching\binary_search_insertion.cpp)）：

```c++
/* 二分查找插入点（存在重复元素） */
int binarySearchInsertion(vector<int> &nums, int target) 
{
    int i = 0, j = nums.size() - 1; // 初始化双闭区间 [0, n-1]
    while (i <= j) {                // 这个等号非常重要
        int m = i + (j - i) / 2;    // 计算中点索引 m
        if (nums[m] < target) {
            i = m + 1;              // target 在区间 [m+1, j] 中
        } else if (nums[m] > target) {
            j = m - 1;              // target 在区间 [i, m-1] 中
        } else {
            j = m - 1;              // 首个小于 target 的元素在区间 [i, m-1] 中
        }
    }
    // 返回插入点 i
    return i;
}
```



## 10.3 二分查找边界

### 10.3.1 查找左边界

> 问题：
>
> 定一个长度为 的有序数组 `nums` ，其中可能包含重复元素。请返回数组中最左一个元素 `target` 的索引。若数组中不包含该元素，则返回 。

**查找插入点本质上是在查找最左一个 `target` 的索引**。数组中可能不包含 `target` ：

- 如果`target`比最小值还小，结束时，$i=0$，$j=-1$，通过判断`nums[i] != target`为真，返回$-1$
- 如果`target`比最大值还大，结束时，$i=size()$，$j=size()-1$,通过判断`i == nums.size()`为真，返回-1
- 如果`target`在序列区间内，通过通过判断`nums[i] != target`为真，返回$-1$，否则返回$i$就是左边界了。

代码如下（[binary_search_edge.cpp](01_code_cpp\10_chapter_searching\binary_search_edge.cpp)）：

```c++
/* 二分查找最左一个 target */
int binarySearchLeftEdge(vector<int> &nums, int target)
{
    // 等价于查找 target 的插入点
    int i = binarySearchInsertion(nums, target);
    // 未找到 target ，返回 -1
    if (i == nums.size() || nums[i] != target)
    {
        return -1;
    }
    // 找到 target ，返回索引 i
    return i;
}
```

### 10.3.2 查找右边界

#### （1） 复用查找左边界

利用查找最左元素的函数来查找最右元素，具体方法为：**将查找最右一个 `target` 转化为查找最左一个 `target + 1`**。

指针$i$指向最左一个 `target + 1`（如果存在），而$j$指向最右一个 `target` ，**因此返回$j$即可**。

代码如下（[binary_search_edge.cpp](01_code_cpp\10_chapter_searching\binary_search_edge.cpp)）：

```c++
/* 二分查找最右一个 target */
int binarySearchRightEdge(vector<int> &nums, int target)
{
    // 转化为查找最左一个 target + 1
    int i = binarySearchInsertion(nums, target + 1);
    // j 指向最右一个 target ，i 指向首个大于 target 的元素
    int j = i - 1;
    // 未找到 target ，返回 -1
    if (j == -1 || nums[j] != target)
    {
        return -1;
    }
    // 找到 target ，返回索引 j
    return j;
}
```

#### （2）转化为查找元素

当数组不包含 `target` 时，最终 和 会分别指向首个大于、小于 `target` 的元素。

我们可以构造一个数组中不存在的元素，用于查找左右边界。

- 查找最左一个 `target` ：可以转化为查找 `target - 0.5` ，并返回指针 。
- 查找最右一个 `target` ：可以转化为查找 `target + 0.5` ，并返回指针 。



## 10.4 哈希优化策略

我们常通过将线性查找替换为哈希查找来降低算法的时间复杂度。

> 问题：
>
> 给定一个整数数组 `nums` 和一个目标元素 `target` ，请在数组中搜索“和”为 `target` 的两个元素，并返回它们的数组索引。返回任意一个解即可。

### 10.4.1 线性查找：以时间换空间

开启一个两层循环，在每轮中判断两个整数的和是否为 `target` ，若是，则返回它们的索引。

此方法的时间复杂度为$O(n^2)$，空间复杂度为$O(1)$，在大数据量下非常耗时。

代码如下（[two_sum.cpp](01_code_cpp\10_chapter_searching\two_sum.cpp)）：

```c++
/* 方法一：暴力枚举 */
vector<int> twoSumBruteForce(vector<int> &nums, int target)
{
    int size = nums.size();
    // 两层循环，时间复杂度为 O(n^2)
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if (nums[i] + nums[j] == target)
                return {i, j};
        }
    }
    return {};
}
```

### 10.4.2 哈希查找：以空间换时间

考虑借助一个哈希表，键值对分别为数组元素和元素索引。

通过哈希查找将时间复杂度从$O(n^2)$降至$O(n)$；维护一个额外的哈希表，空间复杂度为$O(n)$。

```C++
/* 方法二：辅助哈希表 */
vector<int> twoSumHashTable(vector<int> &nums, int target)
{
    int size = nums.size();
    // 辅助哈希表，空间复杂度为 O(n)
    unordered_map<int, int> dic;
    // 单层循环，时间复杂度为 O(n)
    for (int i = 0; i < size; i++)
    {
        if (dic.find(target - nums[i]) != dic.end())
        {
            return {dic[target - nums[i]], i};
        }
        dic.emplace(nums[i], i);
    }
    return {};
}
```

 

## 10.5 重识搜索算法

**搜索算法（searching algorithm）**用于在数据结构（例如数组、链表、树或图）中搜索一个或一组满足特定条件的元素。

搜索算法可根据实现思路分为以下两类：

- 通过**遍历数据结构**来定位目标元素，例如数组、链表、树和图的遍历等。
- 利用**数据组织结构或数据包含的先验信息**，实现高效元素查找，例如二分查找、哈希查找和二叉搜索树查找等。

### 10.5.1 暴力搜索

暴力搜索通过遍历数据结构的每个元素来定位目标元素。

- “线性搜索”适用于数组和链表等线性数据结构。
- “广度优先搜索”和“深度优先搜索”是图和树的两种遍历策略。

优点：无须对数据做预处理和借助额外的数据结构。

此类算法的时间复杂度为$O(n)$。

### 10.5.2 自适应搜索

自适应搜索利用数据的特有属性（例如有序性）来优化搜索过程，从而更高效地定位目标元素。

- “二分查找”利用数据的有序性实现高效查找，仅适用于数组。
- “哈希查找”利用哈希表将搜索数据和目标数据建立为键值对映射，从而实现查询操作。
- “树查找”在特定的树结构（例如二叉搜索树）中，基于比较节点值来快速排除节点，从而定位目标元素。

优点：时间复杂度可达到$O(\log n)$甚至$O(1)$ 。

使用这些算法往往需要对数据进行预处理。

### 10.5.3 搜索方法选取

我们可以使用线性搜索、二分查找、树查找、哈希查找等多种方法。

查找算法效率对比：

|                  | 线性搜索 | 二分查找           | 树查找             | 哈希查找        |
| :--------------- | :------- | :----------------- | :----------------- | :-------------- |
| **查找元素**     | $O(n)$   | $O(\log n)$        | $O(\log n)$        | $O(1)$          |
| **插入元素**     | $O(1)$   | $O(n)$             | $O(\log n)$        | $O(1)$          |
| **删除元素**     | $O(n)$   | $O(n)$             | $O(\log n)$        | $O(1)$          |
| **额外空间**     | $O(1)$   | $O(1)$             | $O(n)$             | $O(n)$          |
| **数据预处理**   | /        | 排序 $O(n \log n)$ | 建树 $O(n \log n)$ | 建哈希表 $O(n)$ |
| **数据是否有序** | 无序     | 有序               | 有序               | 无序            |



# 第11章 排序

## 11.1 排序算法

**排序算法（sorting algorithm）**用于对一组数据按照特定顺序进行排列。

### 11.1.1 评价维度

- **运行效率**
- **就地性**：**原地排序**通过在原数组上直接操作实现排序，无须借助额外的辅助数组。
- **稳定性**：稳定排序在完成排序后，相等元素在数组中的相对顺序不发生改变。
- **自适应性**：自适应排序能够利用输入数据已有的顺序信息来减少计算量。
- **是否基于比较**：**基于比较**的排序依赖比较运算符（$<$、$=$、$>$）来判断元素的相对顺序，从而排序整个数组，理论最优时间复杂度为 。而**非比较排序**不使用比较运算符，时间复杂度可达 ，但其通用性相对较差。

### 11.1.2 理想排序算法

**运行快、原地、稳定、自适应、通用性好**。



## 11.2 选择排序

**选择排序（selection sort）**的工作原理非常简单：开启一个循环，每轮从未排序区间选择最小的元素，将其放到已排序区间的末尾。

代码如下（[selection_sort.cpp](01_code_cpp\11_chapter_sorting\selection_sort.cpp)）：

```c++
/* 选择排序 */
void selectionSort(vector<int> &nums)
{
    int n = nums.size();
    // 外循环：未排序区间为 [i, n-1]
    for (int i = 0; i < n - 1; i++)
    {
        // 内循环：找到未排序区间内的最小元素
        int k = i;
        for (int j = i + 1; j < n; j++)
        {
            if (nums[j] < nums[k])
                k = j; // 记录最小元素的索引
        }
        // 将该最小元素与未排序区间的首个元素交换
        swap(nums[i], nums[k]);
    }
}
```

算法特性：

- **时间复杂度为$O(n^2)$、非自适应排序**：外循环$n-1$轮，内层循环分别为$n-1$、$n-2$、$\dots$、$3$、$2$次内循环，求和得$\frac{(n-1)(n+1)}{2}$。
- **空间复杂度为 、原地排序**：指针$i$和$j$使用常数大小的额外空间。
- **非稳定排序**：原序列=[4,4,3,1,5,2]，第一轮就交行了index=0的4和index=3的1；index=2的4就排在前面了。



## 11.3 冒泡排序

冒泡排序（bubble sort）通过连续地比较与交换相邻元素实现排序。

### 11.3.1 算法流程

冒泡过程可以利用元素交换操作来模拟：从数组最左端开始向右遍历，依次比较相邻元素大小，如果“左元素 > 右元素”就交换二者。遍历完成后，最大的元素会被移动到数组的最右端。

代码如下（[bubble_sort.cpp](01_code_cpp\11_chapter_sorting\bubble_sort.cpp)）：

```c++
/* 冒泡排序 */
void bubbleSort(vector<int> &nums)
{
    // 外循环：未排序区间为 [0, i]
    for (int i = nums.size() - 1; i > 0; i--)
    {
        // 内循环：将未排序区间 [0, i] 中的最大元素交换至该区间的最右端
        for (int j = 0; j < i; j++)
        {
            if (nums[j] > nums[j + 1])
            {
                // 交换 nums[j] 与 nums[j + 1]
                // 这里使用了 std::swap() 函数
                swap(nums[j], nums[j + 1]);
            }
        }
    }
}
```

### 11.3.2 效率优化

如果某轮“冒泡”中没有执行任何交换操作，说明数组已经完成排序，可直接返回结果。因此，可以增加一个标志位 flag 来监测这种情况，一旦出现就立即返回。

冒泡排序的最差时间复杂度和平均时间复杂度仍为$O(n^2)$，但当输入数组完全有序时，可达到最佳时间复杂度$O(n)$。

代码如下（[bubble_sort.cpp](01_code_cpp\11_chapter_sorting\bubble_sort.cpp)）：

```c++
/* 冒泡排序（标志优化）*/
void bubbleSortWithFlag(vector<int> &nums)
{
    // 外循环：未排序区间为 [0, i]
    for (int i = nums.size() - 1; i > 0; i--)
    {
        bool flag = false; // 初始化标志位
        // 内循环：将未排序区间 [0, i] 中的最大元素交换至该区间的最右端
        for (int j = 0; j < i; j++)
        {
            if (nums[j] > nums[j + 1])
            {
                // 交换 nums[j] 与 nums[j + 1]
                // 这里使用了 std::swap() 函数
                swap(nums[j], nums[j + 1]);
                flag = true; // 记录交换元素
            }
        }
        if (!flag)
            break; // 此轮“冒泡”未交换任何元素，直接跳出
    }
}
```

### 11.3.3 算法特性

- **时间复杂度为$O(n^2)$、自适应排序**：各轮“冒泡”遍历的数组长度依次为$n-1$、$n-2$、$\dots$、$2$、$1$，总和为 $\frac{(n-1)n}{2}$。在引入 `flag` 优化后，最佳时间复杂度可达到$O(n)$。
- **空间复杂度为$O(1)$、原地排序**：指针$i$和$j$使用常数大小的额外空间。
- **稳定排序**：由于在“冒泡”中遇到相等元素不交换。



## 11.4 插入排序

**插入排序（insertion sort）**是在未排序区间选择一个基准元素，将该元素与其左侧已排序区间的元素逐一比较大小，并将该元素插入到正确的位置。

### 11.4.1 算法流程

示例代码如下（[insertion_sort.cpp](01_code_cpp\11_chapter_sorting\insertion_sort.cpp)）：

```c++
/* 插入排序 */
void insertionSort(vector<int> &nums)
{
    // 外循环：已排序区间为 [0, i-1]
    for (int i = 1; i < nums.size(); i++)
    {
        int base = nums[i], j = i - 1;
        // 内循环：将 base 插入到已排序区间 [0, i-1] 中的正确位置
        while (j >= 0 && nums[j] > base)
        {
            nums[j + 1] = nums[j]; // 将 nums[j] 向右移动一位
            j--;
        }
        nums[j + 1] = base; // 将 base 赋值到正确位置
    }
}
```

### 11.4.2 算法特性

- **时间复杂度为$O(n^2)$、自适应排序**：在最差情况下，每次插入操作分别需要循环$n-1$、$n-2$、$\dots$、$2$、$1$，总和为 $\frac{(n-1)n}{2}$。在遇到有序数据时，插入操作会提前终止，最佳时间复杂度可达到$O(n)$。
- **空间复杂度为$O(1)$、原地排序**：指针 和 使用常数大小的额外空间。
- **稳定排序**：在插入操作过程中，我们会将元素插入到相等元素的右侧，不会改变它们的顺序。

### 11.4.3 插入排序的优势

插入排序的时间复杂度为$O(n^2)$，在数据量小时，比基于分治的快速排序$O(n\log n)$要快。

冒泡排序、选择排序和插入排序的时间复杂度一样。但

- 冒泡排序的计算开销（交换操作）通常比插入排序更高。
- 如果给定一组部分有序的数据，插入排序通常比选择排序效率更高。选择**排序不稳定**，无法应用于多级排序。



## 11.5 快速排序

快速排序（quick sort）是一种基于分治策略的排序算法。

快速排序的核心操作是“哨兵划分”，其目标是：选择数组中的某个元素作为“基准数”，将所有小于基准数的元素移到其左侧，而大于基准数的元素移到其右侧。

### 11.5.1 算法流程

原数组被划分成三部分：左子数组、基准数、右子数组，且满足“左子数组任意元素$\le$基准数$\le$右子数组任意元素”。因此，我们接下来只需对这两个子数组进行排序。

示例代码如下（[quick_sort.cpp](01_code_cpp\11_chapter_sorting\quick_sort.cpp)）：

```c++
/* 快速排序类 */
class QuickSort
{
private:
    /* 哨兵划分 */
    static int partition(vector<int> &nums, int left, int right)
    {
        // 以 nums[left] 为基准数
        int i = left, j = right;
        while (i < j)
        {
            while (i < j && nums[j] >= nums[left])
                j--;                // 从右向左找首个小于基准数的元素
            while (i < j && nums[i] <= nums[left])
                i++;                // 从左向右找首个大于基准数的元素
            swap(nums[i], nums[j]); // 交换这两个元素
        }
        swap(nums[i], nums[left]); // 将基准数交换至两子数组的分界线
        return i;                  // 返回基准数的索引
    }

public:
    /* 快速排序 */
    static void quickSort(vector<int> &nums, int left, int right)
    {
        // 子数组长度为 1 时终止递归
        if (left >= right)
            return;
        // 哨兵划分
        int pivot = partition(nums, left, right);
        // 递归左子数组、右子数组
        quickSort(nums, left, pivot - 1);
        quickSort(nums, pivot + 1, right);
    }
};
```

### 11.5.2 算法特性

- **时间复杂度为$O(n\log n)$、非自适应排序**：在平均情况下，哨兵划分的递归层数为$\log n$，每层中的总循环数为$n$，总体使用$O(n \log n)$时间。在最差情况下，每轮哨兵划分操作都将长度为$n$的数组划分为长度为$0$和$n-1$的两个子数组，此时递归层数达到$n$，每层中的循环数为$n$，总体使用$O(n^2)$时间。
- **空间复杂度为$O(n)$、原地排序**：在输入数组完全倒序的情况下，达到最差递归深度$n$，使用$O(n)$栈帧空间。排序操作是在原数组上进行的，未借助额外数组。
- **非稳定排序**：在哨兵划分的最后一步，基准数可能会被交换至相等元素的右侧。

### 11.5.3 快速排序为什么快

尽管快速排序的平均时间复杂度与“归并排序”和“堆排序”相同，但通常快速排序的效率更高，主要有以下原因。

- 出现最差情况的概率很低。
- 缓存使用效率高，利用了内存局部性。
- 复杂度的常数系数小：在上述三种算法中，快速排序的比较、赋值、交换等操作的总数量最少。这与“插入排序”比“冒泡排序”更快的原因类似。

### 11.5.4 基准数优化

快速排序在某些输入下的时间效率可能降低。例如完全倒序。

我们可以优化哨兵划分中的基准数的选取策略，在数组中选取三个候选元素（通常为数组的首、尾、中点元素），并将这三个候选元素的中位数作为基准数。时间复杂度劣化至$O(n^2)$的概率大大降低。

示例代码如下（[quick_sort.cpp](01_code_cpp\11_chapter_sorting\quick_sort.cpp)）：

```c++
/* 快速排序类（中位基准数优化） */
class QuickSortMedian
{
private:
    /* 选取三个候选元素的中位数 */
    static int medianThree(vector<int> &nums, int left, int mid, int right)
    {
        int l = nums[left], m = nums[mid], r = nums[right];
        if ((l <= m && m <= r) || (r <= m && m <= l))
            return mid; // m 在 l 和 r 之间
        if ((m <= l && l <= r) || (r <= l && l <= m))
            return left; // l 在 m 和 r 之间
        return right;
    }

    /* 哨兵划分（三数取中值） */
    static int partition(vector<int> &nums, int left, int right)
    {
        // 选取三个候选元素的中位数
        int med = medianThree(nums, left, (left + right) / 2, right);
        // 将中位数交换至数组最左端
        swap(nums[left], nums[med]);
        // 以 nums[left] 为基准数
        int i = left, j = right;
        while (i < j)
        {
            while (i < j && nums[j] >= nums[left])
                j--; // 从右向左找首个小于基准数的元素
            while (i < j && nums[i] <= nums[left])
                i++;                // 从左向右找首个大于基准数的元素
            swap(nums[i], nums[j]); // 交换这两个元素
        }
        swap(nums[i], nums[left]); // 将基准数交换至两子数组的分界线
        return i;                  // 返回基准数的索引
    }

public:
    /* 快速排序 */
    static void quickSort(vector<int> &nums, int left, int right)
    {
        // 子数组长度为 1 时终止递归
        if (left >= right)
            return;
        // 哨兵划分
        int pivot = partition(nums, left, right);
        // 递归左子数组、右子数组
        quickSort(nums, left, pivot - 1);
        quickSort(nums, pivot + 1, right);
    }
};
```

### 11.5.5 递归深度优化

在某些输入下，快速排序可能占用空间较多。如果数组为$m$，一个子数组为$0$，另一个字数组为$m-1$。

比较两个子数组的长度，仅对较短的子数组进行递归。由于较短子数组的长度不会超过$n/2$，因此这种方法能确保递归深度不超过$\log n$，最差空间复杂度优化至$O(\log n)$。

示例代码如下（[quick_sort.cpp](01_code_cpp\11_chapter_sorting\quick_sort.cpp)）：

```c++
/* 快速排序类（递归深度优化） */
class QuickSortTailCall
{
private:
    /* 哨兵划分 */
    static int partition(vector<int> &nums, int left, int right)
    {
        // 以 nums[left] 为基准数
        int i = left, j = right;
        while (i < j)
        {
            while (i < j && nums[j] >= nums[left])
                j--; // 从右向左找首个小于基准数的元素
            while (i < j && nums[i] <= nums[left])
                i++;                // 从左向右找首个大于基准数的元素
            swap(nums[i], nums[j]); // 交换这两个元素
        }
        swap(nums[i], nums[left]); // 将基准数交换至两子数组的分界线
        return i;                  // 返回基准数的索引
    }

public:
    /* 快速排序（递归深度优化） */
    static void quickSort(vector<int> &nums, int left, int right)
    {
        // 子数组长度为 1 时终止
        while (left < right)
        {
            // 哨兵划分操作
            int pivot = partition(nums, left, right);
            // 对两个子数组中较短的那个执行快速排序
            if (pivot - left < right - pivot)
            {
                quickSort(nums, left, pivot - 1); // 递归排序左子数组
                left = pivot + 1;                 // 剩余未排序区间为 [pivot + 1, right]
            }
            else
            {
                quickSort(nums, pivot + 1, right); // 递归排序右子数组
                right = pivot - 1;                 // 剩余未排序区间为 [left, pivot - 1]
            }
        }
    }
};
```

## 11.6 归并排序

归并排序（merge sort）是一种基于分治策略的排序算法，采用先分后治。

“划分阶段”计算数组中点，划分左子数组和右子数组，直至子数组区间长度为 1 时终止。

合并阶段”从底至顶地将左子数组和右子数组合并为一个有序数组。从长度为 1 的子数组开始合并，合并阶段中的每个子数组都是有序的。

归并排序与二叉树后序遍历的递归顺序是一致的。

- **后序遍历**：先递归左子树，再递归右子树，最后处理根节点。
- **归并排序**：先递归左子数组，再递归右子数组，最后处理合并。

```c++
/* 合并左子数组和右子数组 */
void merge(vector<int> &nums, int left, int mid, int right) {
    // 左子数组区间为 [left, mid], 右子数组区间为 [mid+1, right]
    // 创建一个临时数组 tmp ，用于存放合并后的结果
    vector<int> tmp(right - left + 1);
    // 初始化左子数组和右子数组的起始索引
    int i = left, j = mid + 1, k = 0;
    // 当左右子数组都还有元素时，进行比较并将较小的元素复制到临时数组中
    while (i <= mid && j <= right) {
        if (nums[i] <= nums[j])
            tmp[k++] = nums[i++];
        else
            tmp[k++] = nums[j++];
    }
    // 将左子数组和右子数组的剩余元素复制到临时数组中
    while (i <= mid) {
        tmp[k++] = nums[i++];
    }
    while (j <= right) {
        tmp[k++] = nums[j++];
    }
    // 将临时数组 tmp 中的元素复制回原数组 nums 的对应区间
    for (k = 0; k < tmp.size(); k++) {
        nums[left + k] = tmp[k];
    }
}

/* 归并排序 */
void mergeSort(vector<int> &nums, int left, int right) {
    // 终止条件
    if (left >= right)
        return; // 当子数组长度为 1 时终止递归
    // 划分阶段
    int mid = left + (right - left) / 2;    // 计算中点
    mergeSort(nums, left, mid);      // 递归左子数组
    mergeSort(nums, mid + 1, right); // 递归右子数组
    // 合并阶段
    merge(nums, left, mid, right);
}
```

### 11.6.2 算法特性

- **时间复杂度为$O(n \log n )$、非自适应排序**：划分产生高度为$\log n$的递归树，每层合并的总操作数量为$n$，因此总体时间复杂度为$O(n \log n )$。
- **空间复杂度为$O(n)$、非原地排序**：递归深度为$\log n$，使用$O(log n)$大小的栈帧空间。合并操作需要借助辅助数组实现，使用$O(n)$大小的额外空间。
- **稳定排序**：在合并过程中，相等元素的次序保持不变。

### 11.6.3 链表排序

对于链表，归并排序相较于其他排序算法具有显著优势，**可以将链表排序任务的空间复杂度优化至** 。

- **划分阶段**：可以使用“迭代”替代“递归”来实现链表划分工作，从而省去递归使用的栈帧空间。
- **合并阶段**：在链表中，节点增删操作仅需改变引用（指针）即可实现，因此合并阶段（将两个短有序链表合并为一个长有序链表）无须创建额外链表。

对于**链表**，归并排序确实具有独特的优势。让我详细解释为什么链表特别适合归并排序，并给出完整实现。

| 数据结构      | 数组             | 链表                   |
| ------------- | ---------------- | ---------------------- |
| **随机访问**  | O(1)             | O(n)（不适合快速排序） |
| **中间分割**  | O(1)             | O(n)                   |
| **合并操作**  | 需要O(n)额外空间 | 只需修改指针，O(1)空间 |
| **插入/删除** | O(n)             | O(1)                   |

**链表归并排序的核心优势**：

- **O(1)额外空间**（不需要额外数组）
- **O(1)节点重连**（仅修改指针）
- **天然适合自底向上迭代**

代码如下（[merge_sort_link.cpp](01_code_cpp\11_chapter_sorting\merge_sort_link.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class LinkedListMergeSort
{
public:
    // 获取链表长度
    static int getLength(ListNode *head)
    {
        int length = 0;
        while (head)
        {
            length++;
            head = head->next;
        }
        return length;
    }

    // 分割链表：从head开始，取前n个节点，返回剩余部分的头节点
    static ListNode *split(ListNode *head, int n)
    {
        while (--n && head)
        {
            head = head->next;
        }
        if (!head)
            return nullptr;

        ListNode *rest = head->next;
        head->next = nullptr; // 切断链表
        return rest;
    }

    // 合并两个有序链表
    static ListNode *merge(ListNode *l1, ListNode *l2)
    {
        ListNode dummy(0);
        ListNode *tail = &dummy;

        while (l1 && l2)
        {
            if (l1->val <= l2->val)
            {
                tail->next = l1;
                l1 = l1->next;
            }
            else
            {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next; // 更新尾节点
        }

        tail->next = l1 ? l1 : l2; // 左右部分中，剩下的节点
        return dummy.next;
    }

    // 自底向上归并排序（O(1)空间）
    static ListNode *sortList(ListNode *head)
    {
        if (!head || !head->next)
            return head;

        int length = getLength(head);
        ListNode dummy(0);
        dummy.next = head;

        // 步长从1开始，每次翻倍
        for (int step = 1; step < length; step *= 2)
        {
            ListNode *cur = dummy.next; // 当前处理的节点，从第一个节点开始
            ListNode *tail = &dummy;    // 已排序部分的尾节点

            while (cur)
            {
                // 获取第一个子链表
                ListNode *left = cur;
                ListNode *right = split(left, step); // 分割出左子链表
                cur = split(right, step);            // 分割出右子链表，cur指向剩余部分

                // 合并两个子链表
                ListNode *merged = merge(left, right);

                // 连接到已排序部分
                tail->next = merged;

                // 移动tail到合并后链表的末尾
                while (tail->next)
                {
                    tail = tail->next;
                }
            }
        }

        return dummy.next;
    }
};

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* 归并排序 */
    ListNode *head = new ListNode(3);
    head->next = new ListNode(2);
    head->next->next = new ListNode(6);
    head->next->next->next = new ListNode(0);
    head->next->next->next->next = new ListNode(1);
    head->next->next->next->next->next = new ListNode(5);
    head->next->next->next->next->next->next = new ListNode(4);
    cout << "归并排序前链表 = ";
    ListNode *cur = head;
    while (cur)
    {
        cout << cur->val << ", ";
        cur = cur->next;
    }
    cout << "\b\b " << endl;

    head = LinkedListMergeSort::sortList(head);
    cout << "归并排序后链表 = ";
    cur = head;
    while (cur)
    {
        cout << cur->val << ", ";
        cur = cur->next;
    }
    cout << "\b\b " << endl;

    while (head)
    {
        cur = head;
        head = head->next;
        delete cur;
    }

    return 0;
}

```

## 11.7 堆排序

堆排序（heap sort）是一种基于堆数据结构实现的高效排序算法。

我们可以利用已经学过的“建堆操作”和“元素出堆操作”实现堆排序。

- 输入数组并建立小顶堆，此时最小元素位于堆顶。
- 不断执行出堆操作，依次记录出堆元素，即可得到从小到大排序的序列。

### 11.7.1 算法流程

长度为$n$的堆排序流程：

- 输入数组并建立大顶堆。完成后，最大元素位于堆顶。
- 将堆顶元素（第一个元素）与堆底元素（最后一个元素）交换。完成交换后，堆的长度减 ，已排序元素数量加 。
- 从堆顶元素开始，从顶到底执行堆化操作（sift down）。完成堆化后，堆的性质得到修复。
- 循环执行第2和第3步。循环$n-1$轮后，即可完成数组排序。

最后一个叶子节点的父节点就是最后一个非叶子节点。

代码如下（[heap_sort.cpp](01_code_cpp\11_chapter_sorting\heap_sort.cpp)）：

```c++
/* 堆的长度为 n ，从节点 i 开始，从顶至底堆化 */
void siftDown(vector<int> &nums, int n, int i) {
    while (true) {
        // 判断节点 i, l, r 中值最大的节点，记为 ma
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        int ma = i;
        if (l < n && nums[l] > nums[ma])
            ma = l;
        if (r < n && nums[r] > nums[ma])
            ma = r;
        // 若节点 i 最大或索引 l, r 越界，则无须继续堆化，跳出
        if (ma == i) {
            break;
        }
        // 交换两节点
        swap(nums[i], nums[ma]);
        // 循环向下堆化
        i = ma;
    }
}

/* 堆排序 */
void heapSort(vector<int> &nums) {
    // 建堆操作：堆化除叶节点以外的其他所有节点
    // 叶子节点没有子节点，满足堆的性质。
    // 最后一个叶子的索引为 n-1
    // 它的父节点索引 = (n-1-1)/2 = (n-2)/2
    // 由于整数除法的特性：
    //     当n为偶数时：(n-2)/2 = n/2 - 1
    //     当n为奇数时：(n-2)/2 = (n-1)/2 - 0.5，
    //                  整数-0.5向下取整 等整数-1，即(n-1)/2 - 0.5 = (n-1)/2 - 1
    //                  由于除法是整数除法，所以奇数除法n/2与奇数-1除法(n-1)/2相等
    //                  即(n-1)/2 - 0.5 = n/2 -1
    for (int i = nums.size() / 2 - 1; i >= 0; --i) {
        siftDown(nums, nums.size(), i);
    }
    // 从堆中提取最大元素，循环 n-1 轮
    for (int i = nums.size() - 1; i > 0; --i) {
        // 交换根节点与最右叶节点（交换首元素与尾元素）
        swap(nums[0], nums[i]);
        // 以根节点为起点，从顶至底进行堆化
        siftDown(nums, i, 0);
    }
}
```

### 11.7.2 算法特性

- **时间复杂度为$O(n \log n)$、非自适应排序**：建堆操作使用$O(n)$时间。从堆中提取最大元素的时间复杂度为$\log n$，共循环$n-1$轮。
- **空间复杂度为$O(1)$、原地排序**：几个指针变量使用$O(1)$空间。元素交换和堆化操作都是在原数组上进行的。
- **非稳定排序**：在交换堆顶元素和堆底元素时，相等元素的相对位置可能发生变化。



## 11.8 桶排序

“基于比较的排序算法”：选择排序、冒泡排序、插入排序、快速排序、归并排序、堆排序。

“基于比较的排序算法”通过比较大小实现，无法超越$O(n \log n)$。

**桶排序（bucket sort）**是分治策略的一个典型应用。

### 11.8.1 算法流程

桶排序通过设置一些具有大小顺序的桶，每个桶对应一个数据范围，将数据平均分配到各个桶中；然后，在每个桶内部分别执行排序；最终按照桶的顺序将所有数据合并。

代码如下（[bucket_sort.cpp](01_code_cpp\11_chapter_sorting\bucket_sort.cpp)）：

```c++
/* 桶排序 */
void bucketSort(vector<float> &nums) {
    // 初始化 k = n/2 个桶，预期向每个桶分配 2 个元素
    int k = nums.size() / 2;
    vector<vector<float>> buckets(k);
    // 1. 将数组元素分配到各个桶中
    for (float num : nums) {
        // 输入数据范围为 [0, 1)，使用 num * k 映射到索引范围 [0, k-1]
        int i = num * k;
        // 将 num 添加进桶 bucket_idx
        buckets[i].push_back(num);
    }
    // 2. 对各个桶执行排序
    for (vector<float> &bucket : buckets) {
        // 使用内置排序函数，也可以替换成其他排序算法
        sort(bucket.begin(), bucket.end());
    }
    // 3. 遍历桶合并结果
    int i = 0;
    for (vector<float> &bucket : buckets) {
        for (float num : bucket) {
            nums[i++] = num;
        }
    }
}
```

### 11.8.2 算法特性

桶排序适用于处理体量很大的数据。例如，输入数据包含 100 万个元素，由于空间限制，系统内存无法一次性加载所有数据。此时，可以将数据分成 1000 个桶，然后分别对每个桶进行排序，最后将结果合并。

- **时间复杂度为 $O(n+k)$**：假设元素在各个桶内平均分布，那么每个桶内的元素数量为$\frac{n}{k}$。假设排序单个桶使用$O(\frac{n}{k} \log \frac{n}{k})$时间，则排序所有桶使用$O(n \log \frac{n}{k})$时间。**当桶数量$k$比较大时，时间复杂度则趋向于$O(n)$**。合并结果时需要遍历所有桶和元素，花费$O(n+k)$时间。在最差情况下，所有数据被分配到一个桶中，且排序该桶使用$O(n^2)$时间。
- **空间复杂度为 O(n+k)、非原地排序**：需要借助$k$个桶和总共$n$个元素的额外空间。
- **桶排序是否稳定取决于排序桶内元素的算法是否稳定**。

### 11.8.3 如何实现平均分配

桶排序的时间复杂度理论上可以达到$O(n)$，关键在于将元素均匀分配到各个桶中。

为实现平均分配，我们可以先设定一条大致的分界线，将数据粗略地分到 3 个桶中。**分配完毕后，再将商品较多的桶继续划分为 3 个桶，直至所有桶中的元素数量大致相等**。这种方法本质上是创建一棵递归树，目标是让叶节点的值尽可能平均。

如果知道概率分布，**则可以根据数据概率分布设置每个桶的价格分界线**。



## 11.9 计数排序

计数排序（counting sort）通过统计元素数量来实现排序，通常应用于整数数组。

### 11.9.1 简单实现

给定一个长度为$n$的数组 `nums` ，其中的元素都是“非负整数”：

- 遍历数组，找出其中的最大数字，记为$m$，然后创建一个长度为$m+1$的辅助数组 `counter` 。
- **借助 `counter` 统计 `nums` 中各数字的出现次数**，其中 `counter[num]` 对应数字 `num` 的出现次数。统计方法很简单，只需遍历 `nums`（设当前数字为 `num`），每轮将 `counter[num]` 增加 即可。
- **由于 `counter` 的各个索引天然有序，因此相当于所有数字已经排序好了**。接下来，我们遍历 `counter` ，根据各数字出现次数从小到大的顺序填入 `nums` 即可。

代码如下（[]()）：

```c++
/* 计数排序 */
// 简单实现，无法用于排序对象
void countingSortNaive(vector<int> &nums) {
    // 1. 统计数组最大元素 m
    int m = 0;
    for (int num : nums) {
        m = max(m, num);
    }
    // 2. 统计各数字的出现次数
    // counter[num] 代表 num 的出现次数
    vector<int> counter(m + 1, 0);
    for (int num : nums) {
        counter[num]++;
    }
    // 3. 遍历 counter ，将各元素填入原数组 nums
    int i = 0;
    for (int num = 0; num < m + 1; num++) {
        for (int j = 0; j < counter[num]; j++, i++) {
            nums[i] = num;
        }
    }
}
```

从桶排序的角度看，我们可以将计数排序中的计数数组 `counter` 的每个索引视为一个桶，将统计数量的过程看作将各个元素分配到对应的桶中。本质上，计数排序是桶排序在整型数据下的一个特例。

### 11.9.2 完整实现

假设输入数据是商品对象，我们想按照商品价格（类的成员变量）对商品进行排序，而上述简单算法只能给出价格的排序结果。

首先计算 `counter` 的“前缀和”。索引 `i` 处的前缀和 `prefix[i]` 等于数组前 `i` 个元素之和：
$$
prefix[i] = \sum_{j=0}^{i} counter[j]
$$
**前缀和具有明确的意义，`prefix[num] - 1` 代表元素 `num` 在结果数组 `res` 中最后一次出现的索引**。我们倒序遍历原数组 `nums` 的每个元素 `num` ，在每轮迭代中执行以下两步。

- 将 `num` 填入数组 `res` 的索引 `prefix[num] - 1` 处。
- 令前缀和 `prefix[num]` 减小 ，从而得到下次放置 `num` 的索引。

计数排序的实现代码如下所示（[counting_sort.cpp](01_code_cpp\11_chapter_sorting\counting_sort.cpp)）：

```c++
/* 计数排序 */
// 完整实现，可排序对象，并且是稳定排序
void countingSort(vector<int> &nums)
{
    // 1. 统计数组最大元素 m
    int m = 0;
    for (int num : nums)
    {
        m = max(m, num);
    }
    // 2. 统计各数字的出现次数
    // counter[num] 代表 num 的出现次数
    vector<int> counter(m + 1, 0);
    for (int num : nums)
    {
        counter[num]++;
    }
    // 3. 求 counter 的前缀和，将“出现次数”转换为“尾索引”
    // 即 counter[num]-1 是 num 在 res 中最后一次出现的索引
    for (int i = 0; i < m; i++)
    {
        counter[i + 1] += counter[i];
    }
    // 4. 倒序遍历 nums ，将各元素填入结果数组 res
    // 初始化数组 res 用于记录结果
    int n = nums.size();
    vector<int> res(n);
    for (int i = n - 1; i >= 0; i--)
    {
        int num = nums[i];
        res[counter[num] - 1] = num; // 将 num 放置到对应索引处
        counter[num]--;              // 令前缀和自减 1 ，得到下次放置 num 的索引
    }
    // 使用结果数组 res 覆盖原数组 nums
    nums = res;
}
```

### 11.9.3 算法特性

- **时间复杂度为$O(n+m)$、非自适应排序** ：涉及遍历 `nums` 和遍历 `counter` ，都使用线性时间。一般情况下$n \gg m$，时间复杂度趋于$O(n)$。
- **空间复杂度为$O(n+m)$ 、非原地排序**：借助了长度分别为 和 的数组 `res` 和 `counter` 。
- **稳定排序**：由于向 `res` 中填充元素的顺序是“从右向左”的，因此倒序遍历 `nums` 可以避免改变相等元素之间的相对位置，从而实现稳定排序。实际上，正序遍历 `nums` 也可以得到正确的排序结果，但结果是非稳定的。

### 11.9.4 局限性

- **计数排序只适用于非负整数**
- **计数排序适用于数据量大但数据范围较小的情况**。



## 11.10 基数排序

**基数排序（radix sort）**的核心思想与计数排序一致，也通过统计个数来实现排序。在此基础上，基数排序利用数字各位之间的递进关系，依次对每一位进行排序，从而得到最终的排序结果。

### 11.10.1 算法流程

以学号数据为例，假设数字的最低位是第$1$位，最高位是第$8$位：

- 初始化位数$k=1$。
- 对学号的第$k$位执行“计数排序”。完成后，数据会根据第$k$位从小到大排序。
- 将$k$增加$1$，然后返回上一个步骤继续迭代，直到所有位都排序完成后结束。

对于一个$d$进制的数字$x$，要获取其第$k$位$x_k$，可以使用以下计算公式：
$$
x_k = \lfloor \frac{x}{d^{k-1}} \rfloor \mod d
$$
其中$\lfloor a \rfloor$表示对浮点数$a$向下取整，而$\mod d$表示对$d$取模（取余）。对于学号数据，$d=10$且$k \in [1,8]$。

代码如下（[radix_sort.cpp](01_code_cpp\11_chapter_sorting\radix_sort.cpp)）：

```c++
/* 获取元素 num 的第 k 位，其中 exp = 10^(k-1) */
int digit(int num, int exp) {
    // 传入 exp 而非 k 可以避免在此重复执行昂贵的次方计算
    return (num / exp) % 10;
}

/* 计数排序（根据 nums 第 k 位排序） */
void countingSortDigit(vector<int> &nums, int exp) {
    // 十进制的位范围为 0~9 ，因此需要长度为 10 的桶数组
    vector<int> counter(10, 0);
    int n = nums.size();
    // 统计 0~9 各数字的出现次数
    for (int i = 0; i < n; i++) {
        int d = digit(nums[i], exp); // 获取 nums[i] 第 k 位，记为 d
        counter[d]++;                // 统计数字 d 的出现次数
    }
    // 求前缀和，将“出现个数”转换为“数组索引”
    for (int i = 1; i < 10; i++) {
        counter[i] += counter[i - 1];
    }
    // 倒序遍历，根据桶内统计结果，将各元素填入 res
    vector<int> res(n, 0);
    for (int i = n - 1; i >= 0; i--) {
        int d = digit(nums[i], exp);
        int j = counter[d] - 1; // 获取 d 在数组中的索引 j
        res[j] = nums[i];       // 将当前元素填入索引 j
        counter[d]--;           // 将 d 的数量减 1
    }
    // 使用结果覆盖原数组 nums
    for (int i = 0; i < n; i++)
        nums[i] = res[i];
}

/* 基数排序 */
void radixSort(vector<int> &nums) {
    // 获取数组的最大元素，用于判断最大位数
    int m = *max_element(nums.begin(), nums.end());
    // 按照从低位到高位的顺序遍历
    for (int exp = 1; exp <= m; exp *= 10)
        // 对数组元素的第 k 位执行计数排序
        // k = 1 -> exp = 1
        // k = 2 -> exp = 10
        // 即 exp = 10^(k-1)
        countingSortDigit(nums, exp);
}
```

### 11.10.2 算法特性

相较于计数排序，基数排序适用于数值范围较大的情况，**但前提是数据必须可以表示为固定位数的格式，且位数不能过大**。

- **时间复杂度为 、非自适应排序**：设数据量为$n$、数据为$d$进制、最大位数为$k$，则对某一位执行计数排序使用$O(n+d)$时间，排序所有$k$位使用$O((n+d)k)$时间。通常情况下，$d$和$k$都相对较小，时间复杂度趋向$O(n)$。
- **空间复杂度为 、非原地排序**：与计数排序相同，基数排序需要借助长度为$n$和$d$的数组 `res` 和 `counter` 。
- **稳定排序**：当计数排序稳定时，基数排序也稳定；当计数排序不稳定时，基数排序无法保证得到正确的排序结果。



# 第12章 分治

## 12.1 分治算法

**分治（divide and conquer）**，全称分而治之，是一种非常重要且常见的算法策略。包括“分”和“治”两个步骤。

### 12.1.1 如何判断分治问题

- 问题可分解
- 子问题是独立的
- 子问题的解可以合并

### 12.1.2 通过分治提升效率

分治不仅可以有效地解决算法问题，往往还可以提升算法效率。

- 操作数量优化
- 并行计算优化

### 12.1.3 分治常见应用

分治可以用来解决许多经典算法问题。

- 寻找最近点对
- 大整数乘法
- 矩阵乘法
- 汉诺塔问题
- 求解逆序对

分治在算法和数据结构的设计中应用得非常广泛。

- 二分查找
- 归并排序
- 快速排序
- 桶排序
- 树
- 堆
- 哈希表

## 12.2 分治搜索策略

搜索算法分为两大类：

- **暴力搜索**：它通过遍历数据结构实现，时间复杂度为$O(n)$。
- **自适应搜索**：它利用特有的数据组织形式或先验信息，时间复杂度可达到$O(\log n)$甚至$O(1)$。

时间复杂度为$O(\log n)$的搜索算法通常是基于分治策略实现的。

分治能够提升搜索效率，本质上是因为暴力搜索每轮只能排除一个选项，而分治搜索每轮可以排除一半选项。

在之前的章节中，二分查找是基于递推（迭代）实现的。现在我们基于分治（递归）来实现它。代码如下（[binary_search_recur.cpp](01_code_cpp\12_chapter_divide_and_conquer\binary_search_recur.cpp)）：

```c++
/* 二分查找：问题 f(i, j) */
int dfs(vector<int> &nums, int target, int i, int j) {
    // 若区间为空，代表无目标元素，则返回 -1
    if (i > j) {
        return -1;
    }
    // 计算中点索引 m
    int m = (i + j) / 2;
    if (nums[m] < target) {
        // 递归子问题 f(m+1, j)
        return dfs(nums, target, m + 1, j);
    } else if (nums[m] > target) {
        // 递归子问题 f(i, m-1)
        return dfs(nums, target, i, m - 1);
    } else {
        // 找到目标元素，返回其索引
        return m;
    }
}

/* 二分查找 */
int binarySearch(vector<int> &nums, int target) {
    int n = nums.size();
    // 求解问题 f(0, n-1)
    return dfs(nums, target, 0, n - 1);
}
```



## 12.3 构建二叉树问题

> 问题：
>
> 给定一棵二叉树的前序遍历 `preorder` 和中序遍历 `inorder` ，请从中构建二叉树，返回二叉树的根节点。假设二叉树中没有值重复的节点

### 12.3.1 判断是否为分治问题

- 问题可以分解：分解成构建左子树、构建右子树，初始化根节点
- 子问题是独立的：三个问题独立
- 子问题的解可以合并：一旦得到了左子树、右子树和根节点，得到原问题的解。

### 12.3.2 如何划分子树

根据定义，`preorder` 和 `inorder` 都可以划分为三个部分。

- 前序遍历：`[ 根节点 | 左子树 | 右子树 ]` ，例如图 12-5 的树对应 `[ 3 | 9 | 2 1 7 ]` 。
- 中序遍历：`[ 左子树 | 根节点 ｜ 右子树 ]` ，例如图 12-5 的树对应 `[ 9 | 3 | 1 2 7 ]` 。

步骤：

- 前序遍历的首元素 3 是根节点的值。
- 查找根节点 3 在 `inorder` 中的索引，利用该索引可将 `inorder` 划分为 `[ 9 | 3 ｜ 1 2 7 ]` 。
- 根据 `inorder` 的划分结果，易得左子树和右子树的节点数量分别为 1 和 3 ，从而可将 `preorder` 划分为 `[ 3 | 9 | 2 1 7 ]` 。

### 12.3.3 基于变量描述子树区间

几个指针变量：

- 将当前树的根节点在 `preorder` 中的索引记为$i$。
- 将当前树的根节点在 `inorder` 中的索引记为$m$。
- 将当前树在 `inorder` 中的索引区间记为$[l,r]$。

|            | 根节点在 preorder 中的索引 | 子树在 inorder 中的索引区间 |
| :--------- | :------------------------- | :-------------------------- |
| **当前树** | $i$                        | $[l, r]$                    |
| **左子树** | $i + 1$                    | $[l, m - 1]$                |
| **右子树** | $i + 1 + (m - l)$          | $[m + 1, r]$                |

右子树根节点索引中的$m-l$的含义是“左子树的节点数量”。

### 12.3.4 代码实现

代码如下所示（[build_tree.cpp](01_code_cpp\12_chapter_divide_and_conquer\build_tree.cpp)）：

```c++
/* 构建二叉树：分治 */
TreeNode *dfs(vector<int> &preorder, unordered_map<int, int> &inorderMap, int i, int l, int r)
{
    // 子树区间为空时终止
    if (r - l < 0)
        return nullptr;
    // 初始化根节点
    TreeNode *root = new TreeNode(preorder[i]);
    // 查询 m ，从而划分左右子树
    int m = inorderMap[preorder[i]];
    // 子问题：构建左子树
    root->left = dfs(preorder, inorderMap, i + 1, l, m - 1);
    // 子问题：构建右子树
    root->right = dfs(preorder, inorderMap, i + 1 + m - l, m + 1, r);
    // 返回根节点
    return root;
}

/* 构建二叉树 */
TreeNode *buildTree(vector<int> &preorder, vector<int> &inorder)
{
    // 初始化哈希表，存储 inorder 元素到索引的映射
    unordered_map<int, int> inorderMap;
    for (int i = 0; i < inorder.size(); i++)
    {
        inorderMap[inorder[i]] = i;
    }
    TreeNode *root = dfs(preorder, inorderMap, 0, 0, inorder.size() - 1);
    return root;
}
```



## 12.4 汉诺塔问题

在归并排序和构建二叉树中，我们都是将**原问题分解为两个规模为原问题一半的子问题**。然而对于汉诺塔问题，我们**采用不同的分解策略**。

> 问题：
>
> 给定三根柱子，记为 `A`、`B` 和 `C` 。起始状态下，柱子 `A` 上套着 个圆盘，它们从上到下按照从小到大的顺序排列。我们的任务是要把这 个圆盘移到柱子 `C` 上，并保持它们的原有顺序不变（如图 12-10 所示）。在移动圆盘的过程中，需要遵守以下规则。
>
> 1. 圆盘只能从一根柱子顶部拿出，从另一根柱子顶部放入。
> 2. 每次只能移动一个圆盘。
> 3. 小圆盘必须时刻位于大圆盘之上。

**我们将规模为 的汉诺塔问题记作** 。例如 代表将 个圆盘从 `A` 移动至 `C` 的汉诺塔问题。

### 12.4.1 考虑基本情况

对于问题$f(1)$，即当只有一个圆盘时，我们将它直接从 `A` 移动至 `C` 即可。

对于问题$f(2)$，即当有两个圆盘时，**由于要时刻满足小圆盘在大圆盘之上，因此需要借助 `B` 来完成移动**。

- 先将上面的小圆盘从 `A` 移至 `B` 。
- 再将大圆盘从 `A` 移至 `C` 。
- 最后将小圆盘从 `B` 移至 `C` 。

问题$f(2)$的过程可总结为：**将两个圆盘借助 `B` 从 `A` 移至 `C`** 。其中，`C` 称为目标柱、`B` 称为缓冲柱。

### 12.4.2 子问题分解

对于问题$f(3)$，**将 `A` 顶部的两个圆盘看作一个整体**：

- 令 `B` 为目标柱、`C` 为缓冲柱，将两个圆盘从 `A` 移至 `B` 。
- 将 `A` 中剩余的一个圆盘从 `A` 直接移动至 `C` 。
- 令 `C` 为目标柱、`A` 为缓冲柱，将两个圆盘从 `B` 移至 `C` 。

**我们将问题$f(3)$划分为两个子问题$f(2)$和一个子问题$f(1)$** 。

对于问题$f(n)$，划分为两个子问题$f(n-1)$和一个子问题$f(1)$。

- 将$n-1$个圆盘借助 `C` 从 `A` 移至 `B` 。

- 将剩余$1$个圆盘从 `A` 直接移至 `C` 。

- 将$n-1$个圆盘借助 `A` 从 `B` 移至 `C` 。

对于这两个子问题$f(n01)$，**可以通过相同的方式进行递归划分**，直至达到最小子问题$f(1)$。而$f(1)$的解是已知的，只需一次移动操作即可。

### 12.4.3 代码实现

在代码中，我们声明一个递归函数 `dfs(i, src, buf, tar)` ，它的作用是将柱 `src` 顶部的$i$个圆盘借助缓冲柱 `buf` 移动至目标柱 `tar` 。代码如下所示（[hanota.cpp](01_code_cpp\12_chapter_divide_and_conquer\hanota.cpp)）：

```c++
/* 移动一个圆盘 */
void move(vector<int> &src, vector<int> &tar)
{
    // 从 src 顶部拿出一个圆盘
    int pan = src.back();
    src.pop_back();
    // 将圆盘放入 tar 顶部
    tar.push_back(pan);
}

/* 求解汉诺塔问题 f(i) */
void dfs(int i, vector<int> &src, vector<int> &buf, vector<int> &tar)
{
    // 若 src 只剩下一个圆盘，则直接将其移到 tar
    if (i == 1)
    {
        move(src, tar);
        return;
    }
    // 子问题 f(i-1) ：将 src 顶部 i-1 个圆盘借助 tar 移到 buf
    dfs(i - 1, src, tar, buf);
    // 子问题 f(1) ：将 src 剩余一个圆盘移到 tar
    move(src, tar);
    // 子问题 f(i-1) ：将 buf 顶部 i-1 个圆盘借助 src 移到 tar
    dfs(i - 1, buf, src, tar);
}

/* 求解汉诺塔问题 */
void solveHanota(vector<int> &A, vector<int> &B, vector<int> &C)
{
    int n = A.size();
    // 将 A 顶部 n 个圆盘借助 B 移到 C
    dfs(n, A, B, C);
}
```





# 第13章 回溯

## 13.1 回溯算法

**回溯算法（backtracking algorithm）**是一种通过穷举来解决问题的方法，它的核心思想是从一个初始状态出发，暴力搜索所有可能的解决方案，当遇到正确的解则将其记录，直到找到解或者尝试了所有可能的选择都无法找到解为止。

回溯算法通常采用“**深度优先搜索**”来遍历解空间。

> 例题一
>
> 给定一棵二叉树，搜索并记录所有值为 的节点，请返回节点列表。

代码如下（[preorder_traversal_i_compact.cpp](01_code_cpp\13_chapter_backtracking\preorder_traversal_i_compact.cpp)）：

```c++
vector<TreeNode *> res;
/* 前序遍历：例题一 */
void preOrder(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    if (root->val == 7)
    {
        // 记录解
        res.push_back(root);
    }
    preOrder(root->left);
    preOrder(root->right);
}
```

### 13.1.1 尝试与回退

**之所以称之为回溯算法，是因为该算法在搜索解空间时会采用“尝试”与“回退”的策略**。当算法在搜索过程中遇到某个状态无法继续前进或无法得到满足条件的解时，它会撤销上一步的选择，退回到之前的状态，并尝试其他可能的选择。

访问每个节点都代表一次“尝试”，越过叶节点或返回父节点的return则表示“回溯”。

**回退并不仅仅包括函数返回**。为解释这一点，我们对例题一稍作拓展。

> 例题二
>
> 在二叉树中搜索所有值为 的节点，**请返回根节点到这些节点的路径**。

代码如下所示（[preorder_traversal_ii_compact.cpp](01_code_cpp\13_chapter_backtracking\preorder_traversal_ii_compact.cpp)）：

```c++
vector<TreeNode *> path;
vector<vector<TreeNode *>> res;

/* 前序遍历：例题二 */
void preOrder(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    // 尝试
    path.push_back(root);
    if (root->val == 7)
    {
        // 记录解
        res.push_back(path);
    }
    preOrder(root->left);
    preOrder(root->right);
    // 回退
    path.pop_back();
}
```

“尝试”：将当前节点添加进 `path` 来记录路径；

“回退”：将该节点从 `path` 中弹出，**以恢复本次尝试之前的状态**。

**我们可以将尝试和回退理解为“前进”与“撤销”**，两个操作互为逆向。

### 13.1.2 剪枝

复杂的回溯问题通常包含一个或多个约束条件，**约束条件通常可用于“剪枝”**。

> 例题三
>
> 在二叉树中搜索所有值为 的节点，请返回根节点到这些节点的路径，**并要求路径中不包含值为 的节点**。

为了满足以上约束条件，**我们需要添加剪枝操作**：在搜索过程中，若遇到值为 的节点，则提前返回，不再继续搜索。代码如下所示（[preorder_traversal_iii_compact.cpp](01_code_cpp\13_chapter_backtracking\preorder_traversal_iii_compact.cpp)）：

```c++
vector<TreeNode *> path;
vector<vector<TreeNode *>> res;

/* 前序遍历：例题三 */
void preOrder(TreeNode *root)
{
    // 剪枝
    if (root == nullptr || root->val == 3)
    {
        return;
    }
    // 尝试
    path.push_back(root);
    if (root->val == 7)
    {
        // 记录解
        res.push_back(path);
    }
    preOrder(root->left);
    preOrder(root->right);
    // 回退
    path.pop_back();
}
```

“剪枝”：在搜索过程中，**我们“剪掉”了不满足约束条件的搜索分支**，避免许多无意义的尝试，从而提高了搜索效率。

### 11.1.3 框架代码

在以下框架代码中，`state` 表示问题的当前状态，`choices` 表示当前状态下可以做出的选择。

```c++
/* 回溯算法框架 */
void backtrack(State *state, vector<Choice *> &choices, vector<State *> &res) {
    // 判断是否为解
    if (isSolution(state)) {
        // 记录解
        recordSolution(state, res);
        // 不再继续搜索
        return;
    }
    // 遍历所有选择
    for (Choice choice : choices) {
        // 剪枝：判断选择是否合法
        if (isValid(state, choice)) {
            // 尝试：做出选择，更新状态
            makeChoice(state, choice);
            backtrack(state, choices, res);
            // 回退：撤销选择，恢复到之前的状态
            undoChoice(state, choice);
        }
    }
}
```

基于框架代码来解决例题三。状态 `state` 为节点遍历路径，选择 `choices` 为当前节点的左子节点和右子节点，结果 `res` 是路径列表（(preorder_traversal_iii_template.cpp)[01_code_cpp\13_chapter_backtracking\preorder_traversal_iii_template.cpp]）：

```c++
/* 判断当前状态是否为解 */
bool isSolution(vector<TreeNode *> &state)
{
    return !state.empty() && state.back()->val == 7;
}

/* 记录解 */
void recordSolution(vector<TreeNode *> &state, vector<vector<TreeNode *>> &res)
{
    res.push_back(state);
}

/* 判断在当前状态下，该选择是否合法 */
bool isValid(vector<TreeNode *> &state, TreeNode *choice)
{
    return choice != nullptr && choice->val != 3;
}

/* 更新状态 */
void makeChoice(vector<TreeNode *> &state, TreeNode *choice)
{
    state.push_back(choice);
}

/* 恢复状态 */
void undoChoice(vector<TreeNode *> &state, TreeNode *choice)
{
    state.pop_back();
}

/* 回溯算法：例题三 */
void backtrack(vector<TreeNode *> &state, vector<TreeNode *> &choices, vector<vector<TreeNode *>> &res)
{
    // 检查是否为解
    if (isSolution(state))
    {
        // 记录解
        recordSolution(state, res);
    }
    // 遍历所有选择
    for (TreeNode *choice : choices)
    {
        // 剪枝：检查选择是否合法
        if (isValid(state, choice))
        {
            // 尝试：做出选择，更新状态
            makeChoice(state, choice);
            // 进行下一轮选择
            vector<TreeNode *> nextChoices{choice->left, choice->right};
            backtrack(state, nextChoices, res);
            // 回退：撤销选择，恢复到之前的状态
            undoChoice(state, choice);
        }
    }
}
```

根据题意，我们在找到值为 的节点后应该继续搜索，**因此需要将记录解之后的 `return` 语句删除**。

相比基于前序遍历的代码实现，基于回溯算法框架的代码实现虽然显得啰唆，但通用性更好。实际上，**许多回溯问题可以在该框架下解决**。我们只需根据具体问题来定义 `state` 和 `choices` ，并实现框架中的各个方法即可。

### 13.1.4 常用术语

| 名词                  | 定义                                                         | 例题三                                                       |
| :-------------------- | :----------------------------------------------------------- | :----------------------------------------------------------- |
| 解 (solution)         | 解是满足问题特定条件的答案，可能有一个或多个                 | 根节点到节点 7 的满足约束条件的所有路径                      |
| 约束条件 (constraint) | 约束条件是问题中限制解的可行性的条件，通常用于剪枝           | 路径中不包含节点 3                                           |
| 状态 (state)          | 状态表示问题在某一时刻的情况，包括已经做出的选择             | 当前已访问的节点路径，即 path 节点列表                       |
| 尝试 (attempt)        | 尝试是根据可用选择来探索解空间的过程，包括做出选择，更新状态，检查是否为解 | 递归访问左（右）子节点，将节点添加进 path ，判断节点的值是否为 7 |
| 回退 (backtracking)   | 回退指遇到不满足约束条件的状态时，撤销前面做出的选择，回到上一个状态 | 当越过叶节点、结束节点访问、遇到值为 3 的节点时终止搜索，函数返回 |
| 剪枝 (pruning)        | 剪枝是根据问题特性和约束条件避免无意义的搜索路径的方法，可提高搜索效率 | 当遇到值为 3 的节点时，则不再继续搜索                        |

### 13.1.5 优点与局限性

回溯算法本质上是一种深度优先搜索算法，它尝试所有可能的解决方案直到找到满足条件的解。这种方法的优点在于能够找到所有可能的解决方案，而且在合理的剪枝操作下，具有很高的效率。

在处理大规模或者复杂问题时，**回溯算法的运行效率可能难以接受**。

- **时间**：回溯算法通常需要遍历状态空间的所有可能，时间复杂度可以达到指数阶或阶乘阶。
- **空间**：在递归调用中需要保存当前的状态（例如路径、用于剪枝的辅助变量等），当深度很大时，空间需求可能会变得很大。

即便如此，**回溯算法仍然是某些搜索问题和约束满足问题的最佳解决方案**，**关键是如何优化效率**，常见的效率优化方法有两种。

- **剪枝**：避免搜索那些肯定不会产生解的路径，从而节省时间和空间。
- **启发式搜索**：在搜索过程中引入一些策略或者估计值，从而优先搜索最有可能产生有效解的路径。

### 13.1.6 回溯典型例题

回溯算法可用于解决许多搜索问题、约束满足问题和组合优化问题。

**搜索问题**：这类问题的目标是找到满足特定条件的解决方案。

- 全排列问题：给定一个集合，求出其所有可能的排列组合。
- 子集和问题：给定一个集合和一个目标和，找到集合中所有和为目标和的子集。
- 汉诺塔问题：给定三根柱子和一系列大小不同的圆盘，要求将所有圆盘从一根柱子移动到另一根柱子，每次只能移动一个圆盘，且不能将大圆盘放在小圆盘上。

**约束满足问题**：这类问题的目标是找到满足所有约束条件的解。

- $n$皇后：在$n\times n$的棋盘上放置$n$个皇后，使得它们互不攻击。
- 数独：在$9 \times 9$的网格中填入数字$1$~$9$ ，使得每行、每列和每个$3\times 3$子网格中的数字不重复。
- 图着色问题：给定一个无向图，用最少的颜色给图的每个顶点着色，使得相邻顶点颜色不同。

**组合优化问题**：这类问题的目标是在一个组合空间中找到满足某些条件的最优解。

- 0-1 背包问题：给定一组物品和一个背包，每个物品有一定的价值和重量，要求在背包容量限制内，选择物品使得总价值最大。
- 旅行商问题：在一个图中，从一个点出发，访问所有其他点恰好一次后返回起点，求最短路径。
- 最大团问题：给定一个无向图，找到最大的完全子图，即子图中的任意两个顶点之间都有边相连。

请注意，对于许多组合优化问题，回溯不是最优解决方案。

- 0-1 背包问题通常使用动态规划解决，以达到更高的时间效率。
- 旅行商是一个著名的 NP-Hard 问题，常用解法有遗传算法和蚁群算法等。
- 最大团问题是图论中的一个经典问题，可用贪心算法等启发式算法来解决。



## 13.2 全排列问题

全排列问题是在给定一个集合（如一个数组或字符串）的情况下，找出其中元素的所有可能的排列。

### 13.2.1 无相等元素的情况

> 问题：
>
> 输入一个整数数组，其中不包含重复元素，返回所有可能的排列。

从回溯算法的角度看，**我们可以把生成排列的过程想象成一系列选择的结果**。

从回溯代码的角度看，候选集合 `choices` 是输入数组中的所有元素，状态 `state` 是直至目前已被选择的元素。

每个元素只允许被选择一次，**因此 `state` 中的所有元素都应该是唯一的**。

#### （1）重复选择剪枝

为了实现每个元素只被选择一次，我们考虑引入一个布尔型数组 `selected` ，其中 `selected[i]` 表示 `choices[i]` 是否已被选择，并基于它实现以下剪枝操作。

- 在做出选择 `choice[i]` 后，我们就将 `selected[i]` 赋值为$True$，代表它已被选择。
- 遍历选择列表 `choices` 时，跳过所有已被选择的节点，即剪枝。

假设我们第一轮选择 1 ，第二轮选择 3 ，第三轮选择 2 ，则需要在第二轮剪掉元素 1 的分支，在第三轮剪掉元素 1 和元素 3 的分支。

该剪枝操作将搜索空间大小从$n^n$减小至$n!$。

### （2）代码实现

代码如下（[permutations_i.cpp](01_code_cpp\13_chapter_backtracking\permutations_i.cpp)）：

```c++
/* 回溯算法：全排列 I */
void backtrack(vector<int> &state, const vector<int> &choices, vector<bool> &selected, vector<vector<int>> &res)
{
    // 当状态长度等于元素数量时，记录解
    if (state.size() == choices.size())
    {
        res.push_back(state);
        return;
    }
    // 遍历所有选择
    for (int i = 0; i < choices.size(); i++)
    {
        int choice = choices[i];
        // 剪枝：不允许重复选择元素
        if (!selected[i])
        {
            // 尝试：做出选择，更新状态
            selected[i] = true;
            state.push_back(choice);
            // 进行下一轮选择
            backtrack(state, choices, selected, res);
            // 回退：撤销选择，恢复到之前的状态
            selected[i] = false;
            state.pop_back();
        }
    }
}

/* 全排列 I */
vector<vector<int>> permutationsI(vector<int> nums)
{
    vector<int> state;
    vector<bool> selected(nums.size(), false);
    vector<vector<int>> res;
    backtrack(state, nums, selected, res);
    return res;
}
```

### 13.2.2 考虑相等元素的情况

> 问题：
>
> 输入一个整数数组，**数组中可能包含重复元素**，返回所有不重复的排列。

例如：[1, 1, 2]

一种去重方法是得到序列后，通过哈希集合进行去重。

但**生成重复排列的搜索分支没有必要，应当提前识别并剪枝**，这样可以进一步提升算法效率。

#### （1）相等元素剪枝

第一轮选择任何一个1，其后续的序列都是一样的，所以第一轮选择1后，可以去除重复1的所有序列。同理，第二轮如果选择了其中一个1，剪枝另一个1的情况。

#### （2）代码实现

代码实现（[permutations_ii.cpp](01_code_cpp\13_chapter_backtracking\permutations_ii.cpp)）：

```c++
/* 回溯算法：全排列 II */
void backtrack(vector<int> &state, const vector<int> &choices, vector<bool> &selected, vector<vector<int>> &res)
{
    // 当状态长度等于元素数量时，记录解
    if (state.size() == choices.size())
    {
        res.push_back(state);
        return;
    }
    // 遍历所有选择
    unordered_set<int> duplicated;
    for (int i = 0; i < choices.size(); i++)
    {
        int choice = choices[i];
        // 剪枝：不允许重复选择元素 且 不允许重复选择相等元素
        if (!selected[i] && duplicated.find(choice) == duplicated.end())
        {
            // 尝试：做出选择，更新状态
            duplicated.emplace(choice); // 记录选择过的元素值
            selected[i] = true;
            state.push_back(choice);
            // 进行下一轮选择
            backtrack(state, choices, selected, res);
            // 回退：撤销选择，恢复到之前的状态
            selected[i] = false;
            state.pop_back();
        }
    }
}

/* 全排列 II */
vector<vector<int>> permutationsII(vector<int> nums)
{
    vector<int> state;
    vector<bool> selected(nums.size(), false);
    vector<vector<int>> res;
    backtrack(state, nums, selected, res);
    return res;
}
```

假设元素两两之间互不相同，则$n$个元素共有$n!$种排列（阶乘）；在记录结果时，需要复制长度为$n$的列表，使用$O(n)$时间。**因此时间复杂度为$O(n!n)$** 。

最大递归深度为$n$，使用$O(n)$栈帧空间。`selected`使用$O(n)$空间。同一时刻最多共有$n$个`duplicated`，使用$O(n^2)$空间。因此空间复杂度为$O(n^2)$。

#### （3）两种剪枝对比

请注意，虽然 `selected` 和 `duplicated` 都用于剪枝，但两者的目标不同。

- **重复选择剪枝**：整个搜索过程中只有一个 `selected` 。它记录的是当前状态中包含哪些元素，其作用是避免某个元素在 `state` 中重复出现。
- **相等元素剪枝**：每轮选择（每个调用的 `backtrack` 函数）都包含一个 `duplicated` 。它记录的是在本轮遍历（`for` 循环）中哪些元素已被选择过，其作用是保证相等元素只被选择一次。



## 13.3 子集和问题

### 13.3.1 无重复元素的情况

> 问题
>
> 给定一个正整数数组 `nums` 和一个目标正整数 `target` ，请找出所有可能的组合，使得组合中的元素和等于 `target` 。给定数组无重复元素，每个元素可以被选取多次。请以列表形式返回这些组合，列表中不应包含重复组合。

例如，输入集合$\{3,4,5\}$和目标整数$9$，解为$\{3,3,3\},\{4,5\}$。需要注意以下两点。

- 输入集合中的元素可以被无限次重复选取。
- 子集不区分元素顺序，比如$\{4,5\}$和$\{5,4\}$是同一个子集。

#### （1）参考全排列解法

类似于全排列问题，我们可以把子集的生成过程想象成一系列选择的结果，并在选择过程中实时更新“元素和”。

- 当元素和等于`target`时，就将子集记录至结果列表。
- 当元素和大于`target`时，就剪枝。

而与全排列问题不同的是，**本题集合中的元素可以被无限次选取**，因此无须借助 `selected` 布尔列表来记录元素是否已被选择。我们可以对全排列代码进行小幅修改，初步得到解题代码（[subset_sum_i_naive.cpp](01_code_cpp\13_chapter_backtracking\subset_sum_i_naive.cpp)）：

```c++
/* 回溯算法：子集和 I */
void backtrack(vector<int> &state, int target, int total, vector<int> &choices, vector<vector<int>> &res)
{
    // 子集和等于 target 时，记录解
    if (total == target)
    {
        res.push_back(state);
        return;
    }
    // 遍历所有选择
    for (size_t i = 0; i < choices.size(); i++)
    {
        // 剪枝：若子集和超过 target ，则跳过该选择
        if (total + choices[i] > target)
        {
            continue;
        }
        // 尝试：做出选择，更新元素和 total
        state.push_back(choices[i]);
        // 进行下一轮选择
        backtrack(state, target, total + choices[i], choices, res);
        // 回退：撤销选择，恢复到之前的状态
        state.pop_back();
    }
}

/* 求解子集和 I（包含重复子集） */
vector<vector<int>> subsetSumINaive(vector<int> &nums, int target)
{
    vector<int> state;       // 状态（子集）
    int total = 0;           // 子集和
    vector<vector<int>> res; // 结果列表（子集列表）
    backtrack(state, target, total, nums, res);
    return res;
}
```

**虽然成功找出了所有和为 的子集，但其中存在重复的子集$\{4,5\}$和$\{ 5,4\}$** 。

选$4$后选$5$与先选$5$后选$4$是不同的分支，但对应同一个子集。

为了去除重复子集，**一种直接的思路是对结果列表进行去重**。但这个方法效率很低，有两方面原因。

- 当数组元素较多，尤其是当 `target` 较大时，搜索过程会产生大量的重复子集。
- 比较子集（数组）的异同非常耗时，需要先排序数组，再比较数组中每个元素的异同。

#### （2）重复子集剪枝

我们考虑在搜索过程中通过剪枝进行去重。

第一轮和第二轮分别选择3和4时，所有子集为$\{3,4,\dots \}$；当第一轮选择$4$时，则第二轮应该跳过$3$。

每一层的选择都是从左到右被逐个尝试的，因此越靠右的分支被剪掉的越多。

总结来看，给定输入数组$\{x_1,x_2,\dots,x_n\}$，设搜索过程中的选择序列为$\{x_{i_1},x_{i_2},\dots,x_{i_m}\}$，则该选择序列需要满足$i_1 \le i_2 \le \dots \le i_m$，**不满足该条件的选择序列都会造成重复，应当剪枝**。

#### （3）代码实现

为实现该剪枝，我们初始化变量`start`，用于指示遍历起始点。当做出选择$x_i$ 后，设定下一轮从索引$i$开始遍历。这样做就可以让选择序列满足$i_1 \le i_2 \le \dots \le i_m$，从而保证子集唯一。

除此之外，我们还对代码进行了以下两项优化。

- 在开启搜索前，先将数组 `nums` 排序。在遍历所有选择时，**当子集和超过 `target` 时直接结束循环**，因为后边的元素更大，其子集和一定超过 `target` 。
- 省去元素和变量 `total` ，**通过在 `target` 上执行减法来统计元素和**，当 `target` 等于0时记录解。

代码如下（[subset_sum_i.cpp](01_code_cpp\13_chapter_backtracking\subset_sum_i.cpp)）：

```c++
/* 回溯算法：子集和 I */
void backtrack(vector<int> &state, int target, vector<int> &choices, int start, vector<vector<int>> &res)
{
    // 子集和等于 target 时，记录解
    if (target == 0)
    {
        res.push_back(state);
        return;
    }
    // 遍历所有选择
    // 剪枝二：从 start 开始遍历，避免生成重复子集
    for (int i = start; i < choices.size(); i++)
    {
        // 剪枝一：若子集和超过 target ，则直接结束循环
        // 这是因为数组已排序，后边元素更大，子集和一定超过 target
        if (target - choices[i] < 0)
        {
            break;
        }
        // 尝试：做出选择，更新 target, start
        state.push_back(choices[i]);
        // 进行下一轮选择
        backtrack(state, target - choices[i], choices, i, res);
        // 回退：撤销选择，恢复到之前的状态
        state.pop_back();
    }
}

/* 求解子集和 I */
vector<vector<int>> subsetSumI(vector<int> &nums, int target)
{
    vector<int> state;              // 状态（子集）
    sort(nums.begin(), nums.end()); // 对 nums 进行排序
    int start = 0;                  // 遍历起始点
    vector<vector<int>> res;        // 结果列表（子集列表）
    backtrack(state, target, nums, start, res);
    return res;
}
```

### 13.3.2 考虑重复元素的情况

> 问题：
>
> 给定一个正整数数组 `nums` 和一个目标正整数 `target` ，请找出所有可能的组合，使得组合中的元素和等于 `target` 。**给定数组可能包含重复元素，每个元素只可被选择一次**。请以列表形式返回这些组合，列表中不应包含重复组合。

相比于上题，**本题的输入数组可能包含重复元素**，这引入了新的问题。例如，给定数组$[4, \hat{4}, 5]$和目标元素$9$，则现有代码的输出结果为$[4,5],[\hat{4},5]$，出现了重复子集。

**造成这种重复的原因是相等元素在某轮中被多次选择**。第一轮共有三个选择，其中两个都为 ，会产生两个重复的搜索分支，从而输出重复子集；同理，第二轮的两个 也会产生重复子集。

#### （1）相等元素剪枝

**我们需要限制相等元素在每一轮中只能被选择一次**。实现方式比较巧妙：由于数组是已排序的，因此相等元素都是相邻的。这意味着在某轮选择中，若当前元素与其左边元素相等，则说明它已经被选择过，因此直接跳过当前元素。

与此同时，**本题规定每个数组元素只能被选择一次**。幸运的是，我们也可以利用变量 `start` 来满足该约束：当做出选择$x_i$后，设定下一轮从索引$i+1$开始向后遍历。这样既能去除重复子集，也能避免重复选择元素。

#### （2）代码实现

代码如下（[subset_sum_ii.cpp](subset_sum_ii.cpp)）

```c++
/* 回溯算法：子集和 II */
void backtrack(vector<int> &state, int target, vector<int> &choices, int start, vector<vector<int>> &res)
{
    // 子集和等于 target 时，记录解
    if (target == 0)
    {
        res.push_back(state);
        return;
    }
    // 遍历所有选择
    // 剪枝二：从 start 开始遍历，避免生成重复子集
    // 剪枝三：从 start 开始遍历，避免重复选择同一元素
    for (int i = start; i < choices.size(); i++)
    {
        // 剪枝一：若子集和超过 target ，则直接结束循环
        // 这是因为数组已排序，后边元素更大，子集和一定超过 target
        if (target - choices[i] < 0)
        {
            break;
        }
        // 剪枝四：如果该元素与左边元素相等，说明该搜索分支重复，直接跳过
        if (i > start && choices[i] == choices[i - 1])
        {
            continue;
        }
        // 尝试：做出选择，更新 target, start
        state.push_back(choices[i]);
        // 进行下一轮选择
        backtrack(state, target - choices[i], choices, i + 1, res);
        // 回退：撤销选择，恢复到之前的状态
        state.pop_back();
    }
}

/* 求解子集和 II */
vector<vector<int>> subsetSumII(vector<int> &nums, int target)
{
    vector<int> state;              // 状态（子集）
    sort(nums.begin(), nums.end()); // 对 nums 进行排序
    int start = 0;                  // 遍历起始点
    vector<vector<int>> res;        // 结果列表（子集列表）
    backtrack(state, target, nums, start, res);
    return res;
}
```



## 13.4 n皇后问题

> 问题：
>
> 根据国际象棋的规则，皇后可以攻击与同处一行、一列或一条斜线上的棋子。给定 个皇后和一个 大小的棋盘，寻找使得所有皇后之间无法相互攻击的摆放方案。

当$n=4$时，共可以找到两个解。从回溯算法的角度看，$n \times n$大小的棋盘共有$n^2$个格子，给出了所有的选择 `choices` 。在逐个放置皇后的过程中，棋盘状态在不断地变化，每个时刻的棋盘就是状态 `state` 。

本题的三个约束条件：**多个皇后不能在同一行、同一列、同一条对角线上**。

#### （1）逐行放置策略

皇后的数量和棋盘的行数都为$n$，因此我们容易得到一个推论：**棋盘每行都允许且只允许放置一个皇后**。

我们可以采取逐行放置策略：从第一行开始，在每行放置一个皇后，直至最后一行结束。

从本质上看，**逐行放置策略起到了剪枝的作用**，它避免了同一行出现多个皇后的所有搜索分支。

#### （2）列与对角线剪枝

为了满足列约束，我们可以利用一个长度为$n$的布尔型数组 `cols` 记录每一列是否有皇后。在每次决定放置前，我们通过 `cols` 将已有皇后的列进行剪枝，并在回溯中动态更新 `cols` 的状态。

设棋盘中某个格子的行列索引为$(row,col)$，选定矩阵中的某条主对角线，我们发现该对角线上所有格子的行索引减列索引都相等，**即主对角线上所有格子的$row-col$为恒定值**。

如果两个格子满足$row_1-col_1=row_2-col_2$，则它们一定处在同一条主对角线上。利用该规律，我们可以借助数组 `diags1` 记录每条主对角线上是否有皇后。

同理，**次对角线上的所有格子的$row+col$是恒定值**。我们同样也可以借助数组 `diags2` 来处理次对角线约束。

#### （3）代码实现

 $n$维方阵中$row-col$的范围是$[-n+1,n-1]$，$row+col$的范围是$[0,2n-2]$，所以主对角线和次对角线的数量都为$2n-1$，即数组 `diags1` 和 `diags2` 的长度都为$2n-1$。

代码如下（[n_queens.cpp](01_code_cpp\13_chapter_backtracking\n_queens.cpp)）：

```c++
/* 回溯算法：n 皇后 */
void backtrack(int row,
               int n,
               vector<vector<string>> &state,
               vector<vector<vector<string>>> &res,
               vector<bool> &cols,
               vector<bool> &diags1,
               vector<bool> &diags2)
{
    // 当放置完所有行时，记录解
    if (row == n)
    {
        res.push_back(state);
        return;
    }
    // 遍历所有列
    for (int col = 0; col < n; col++)
    {
        // 计算该格子对应的主对角线和次对角线
        int diag1 = row - col + n - 1;
        int diag2 = row + col;
        // 剪枝：不允许该格子所在列、主对角线、次对角线上存在皇后
        if (!cols[col] && !diags1[diag1] && !diags2[diag2])
        {
            // 尝试：将皇后放置在该格子
            state[row][col] = "Q";
            cols[col] = diags1[diag1] = diags2[diag2] = true;
            // 放置下一行
            backtrack(row + 1, n, state, res, cols, diags1, diags2);
            // 回退：将该格子恢复为空位
            state[row][col] = "#";
            cols[col] = diags1[diag1] = diags2[diag2] = false;
        }
    }
}

/* 求解 n 皇后 */
vector<vector<vector<string>>> nQueens(int n)
{
    // 初始化 n*n 大小的棋盘，其中 'Q' 代表皇后，'#' 代表空位
    vector<vector<string>> state(n, vector<string>(n, "#"));
    vector<bool> cols(n, false);           // 记录列是否有皇后
    vector<bool> diags1(2 * n - 1, false); // 记录主对角线上是否有皇后
    vector<bool> diags2(2 * n - 1, false); // 记录次对角线上是否有皇后
    vector<vector<vector<string>>> res;

    backtrack(0, n, state, res, cols, diags1, diags2);

    return res;
}
```

逐行放置$n$次，考虑列约束，则从第一行到最后一行分别有$n$、$n-1$、$\dots$、$2$、$1$ 个选择，使用$O(n!)$时间。当记录解时，需要复制矩阵 `state` 并添加进 `res` ，复制操作使用$O(n^2)$时间。因此，**总体时间复杂度为**$O(n!\cdot n^2)$。实际上，根据对角线约束的剪枝也能够大幅缩小搜索空间，因而搜索效率往往优于以上时间复杂度。

数组 `state` 使用$O(n^2)$空间，数组 `cols`、`diags1` 和 `diags2` 皆使用$O(n)$空间。最大递归深度为$n$，使用$O(n)$栈帧空间。因此，**空间复杂度为**$O(n^2)$。



## 13.5 理解回溯和递归的关系

总的来看，回溯是一种“算法策略”，而递归更像是一个“工具”。

- 回溯算法通常基于递归实现。然而，回溯是递归的应用场景之一，是递归在搜索问题中的应用。
- 递归的结构体现了“子问题分解”的解题范式，常用于解决分治、回溯、动态规划（记忆化递归）等问题。





# 第14章 动态规划

小溪汇入河流，江河汇入大海。

动态规划将小问题的解汇集成大问题的答案，一步步引领我们走向解决问题的彼岸。

## 14.1 初探动态规划

**动态规划（dynamic programming）**是一个重要的算法范式，它将一个问题分解为一系列更小的子问题，并通过存储子问题的解来避免重复计算，从而大幅提升时间效率。

在本节中，我们从一个经典例题入手，先给出它的暴力回溯解法，观察其中包含的重叠子问题，再逐步导出更高效的动态规划解法。

> **爬楼梯**
>
> 给定一个共有$n$阶的楼梯，你每步可以上$1$阶或者$2$阶，请问有多少种方案可以爬到楼顶？

对于一个$3$阶楼梯，共有$3$种方案可以爬到楼顶。

- 0，1，2，3
- 0，2，3
- 0，1，3

本题的目标是求解方案数量，**我们可以考虑通过回溯来穷举所有可能性**。具体来说，将爬楼梯想象为一个多轮选择的过程：从地面出发，每轮选择上 阶或 阶，每当到达楼梯顶部时就将方案数量加 ，当越过楼梯顶部时就将其剪枝。代码如下所示（[climbing_stairs_backtrack.cpp](01_code_cpp\14_chapter_dynamic_programming\climbing_stairs_backtrack.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 回溯 */
void backtrack(vector<int> &choices, int state, int n, vector<int> &res)
{
    // 当爬到第 n 阶时，方案数量加 1
    if (state == n)
        res[0]++;
    // 遍历所有选择
    for (auto &choice : choices)
    {
        // 剪枝：不允许越过第 n 阶
        if (state + choice > n)
            continue;
        // 尝试：做出选择，更新状态
        backtrack(choices, state + choice, n, res);
        // 回退
    }
}

/* 爬楼梯：回溯 */
int climbingStairsBacktrack(int n)
{
    vector<int> choices = {1, 2}; // 可选择向上爬 1 阶或 2 阶
    int state = 0;                // 从第 0 阶开始爬
    vector<int> res = {0};        // 使用 res[0] 记录方案数量
    backtrack(choices, state, n, res);
    return res[0];
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n = 9;

    int res = climbingStairsBacktrack(n);
    cout << "爬 " << n << " 阶楼梯共有 " << res << " 种方案" << endl;

    return 0;
}

```

### 14.1.1 方法一：暴力搜索

回溯算法通常并不显式地对问题进行拆解，而是将求解问题看作一系列决策步骤，通过试探和剪枝，搜索所有可能的解。

我们可以尝试从问题分解的角度分析这道题。设爬到第$i$阶共有$dp[i]$种方案，那么$dp[i]$就是原问题，其子问题包括：
$$
dp[i-1],dp[i-2],\dots,dp[2],dp[1]
$$
由于每轮只能上$1$阶或$2$阶，因此当我们站在第$i$阶楼梯上时，上一轮只可能站在第$i-1$阶或第$i-2$阶上。换句话说，我们只能从第$i-1$阶或第$i-2$阶迈向第$i$阶。

由此便可得出一个重要推论：**爬到第$i-1$阶的方案数加上爬到第$i-2$阶的方案数就等于爬到第$i$阶的方案数**。公式如下：
$$
dp[i]=dp[i-1]+dp[i-2]
$$
这意味着在爬楼梯问题中，各个子问题之间存在递推关系，**原问题的解可以由子问题的解构建得来**。

我们可以根据递推公式得到暴力搜索解法。以$dp[i]$为起始点，**递归地将一个较大问题拆解为两个较小问题的和**，直至到达最小子问题$dp[1]$和$dp[2]$时返回。其中，最小子问题的解是已知的，即$dp[1]=1$、$dp[2]=2$，表示爬到第$1$、$2$阶分别有$1$、$2$种方案。

观察以下代码，它和标准回溯代码都属于深度优先搜索，但更加简洁（[climbing_stairs_dfs.cpp](01_code_cpp\14_chapter_dynamic_programming\climbing_stairs_dfs.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 搜索 */
int dfs(int i) {
    // 已知 dp[1] 和 dp[2] ，返回之
    if (i == 1 || i == 2)
        return i;
    // dp[i] = dp[i-1] + dp[i-2]
    int count = dfs(i - 1) + dfs(i - 2);
    return count;
}

/* 爬楼梯：搜索 */
int climbingStairsDFS(int n) {
    return dfs(n);
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n = 9;

    int res = climbingStairsDFS(n);
    cout << "爬 " << n << " 阶楼梯共有 " << res << " 种方案" << endl;

    return 0;
}

```

对于问题$dp[n]$，其递归树的深度为$n$，时间复杂度为$O(2^n)$。指数阶属于爆炸式增长，如果我们输入一个比较大的$n$，则会陷入漫长的等待之中。

**指数阶的时间复杂度是“重叠子问题”导致的**。例如$dp[9]$被分解为$dp[8]$和$dp[7]$，$dp[8]$被分解为$dp[7]$和$dp[6]$，两者都包含子问题$dp[7]$。

以此类推，子问题中包含更小的重叠子问题，子子孙孙无穷尽也。绝大部分计算资源都浪费在这些重叠的子问题上。

### 14.1.2 方法二：记忆化搜索

为了提升算法效率，**我们希望所有的重叠子问题都只被计算一次**。为此，我们声明一个数组 `mem` 来记录每个子问题的解，并在搜索过程中将重叠子问题剪枝。

- 当首次计算$dp[i]$时，我们将其记录至`mem[i]`，以便之后使用。
- 当再次需要计算$dp[i]$时，我们便可直接从`mem[i]`中获取结果，从而避免重复计算该子问题。

代码如下所示（[climbing_stairs_dfs_mem.cpp](01_code_cpp\14_chapter_dynamic_programming\climbing_stairs_dfs_mem.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 记忆化搜索 */
int dfs(int i, vector<int> &mem)
{
    // 已知 dp[1] 和 dp[2] ，返回之
    if (i == 1 || i == 2)
        return i;
    // 若存在记录 dp[i] ，则直接返回之
    if (mem[i] != -1)
        return mem[i];
    // dp[i] = dp[i-1] + dp[i-2]
    int count = dfs(i - 1, mem) + dfs(i - 2, mem);
    // 记录 dp[i]
    mem[i] = count;
    return count;
}

/* 爬楼梯：记忆化搜索 */
int climbingStairsDFSMem(int n)
{
    // mem[i] 记录爬到第 i 阶的方案总数，-1 代表无记录
    vector<int> mem(n + 1, -1);
    return dfs(n, mem);
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    return 0;
}

```

**经过记忆化处理后，所有重叠子问题都只需计算一次，时间复杂度优化至**$O(n)$，这是一个巨大的飞跃。

### 14.1.3 方法三：动态规划

**记忆化搜索是一种“从顶至底”的方法**：我们从原问题（根节点）开始，递归地将较大子问题分解为较小子问题，直至解已知的最小子问题（叶节点）。之后，通过回溯逐层收集子问题的解，构建出原问题的解。

与之相反，**动态规划是一种“从底至顶”的方法**：从最小子问题的解开始，迭代地构建更大子问题的解，直至得到原问题的解。

由于动态规划不包含回溯过程，因此只需使用循环迭代实现，无须使用递归。在以下代码中，我们初始化一个数组 `dp` 来存储子问题的解，它起到了与记忆化搜索中数组 `mem` 相同的记录作用：

代码如下（[climbing_stairs_dp.cpp](01_code_cpp\14_chapter_dynamic_programming\climbing_stairs_dp.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 爬楼梯：动态规划 */
int climbingStairsDP(int n) {
    if (n == 1 || n == 2)
        return n;
    // 初始化 dp 表，用于存储子问题的解
    vector<int> dp(n + 1);
    // 初始状态：预设最小子问题的解
    dp[1] = 1;
    dp[2] = 2;
    // 状态转移：从较小子问题逐步求解较大子问题
    for (int i = 3; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    int n = 9;

    int res = climbingStairsDP(n);
    cout << "爬 " << n << " 阶楼梯共有 " << res << " 种方案" << endl;

    return 0;
}

```

与回溯算法一样，动态规划也使用“状态”概念来表示问题求解的特定阶段，每个状态都对应一个子问题以及相应的局部最优解。例如，爬楼梯问题的状态定义为当前所在楼梯阶数$i$。

根据以上内容，我们可以总结出动态规划的常用术语。

- 将数组`dp`称为**dp表**， 表示状态$i$对应子问题的解。
- 将最小子问题对应的状态（第$1$阶和第$2$阶楼梯）称为**初始状态**。
- 将递推公式$dp[i]=dp[i-1]+dp[i-2]$称为**状态转移方程**。

### 14.1.4 空间优化

细心的读者可能发现了，**由于$dp[i]$只与$dp[i-1]$和$dp[i-2]$有关，因此我们无须使用一个数组`dp`来存储所有子问题的解**，而只需两个变量滚动前进即可。代码如下所示（[climbing_stairs_dp.cpp](01_code_cpp\14_chapter_dynamic_programming\climbing_stairs_dp.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 爬楼梯：空间优化后的动态规划 */
int climbingStairsDPComp(int n) {
    if (n == 1 || n == 2)
        return n;
    int a = 1, b = 2;
    for (int i = 3; i <= n; i++) {
        int tmp = b;
        b = a + b;
        a = tmp;
    }
    return b;
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    int n = 9;

    res = climbingStairsDPComp(n);
    cout << "爬 " << n << " 阶楼梯共有 " << res << " 种方案" << endl;
    return 0;
}

```

由于省去了数组 `dp` 占用的空间，因此空间复杂度从$O(n)$降至$O(1)$。

在动态规划问题中，当前状态往往仅与前面有限个状态有关，这时我们可以只保留必要的状态，通过“降维”来节省内存空间。**这种空间优化技巧被称为“滚动变量”或“滚动数组”**。



## 14.2 动态规划问题特性

实际上，子问题分解是一种通用的算法思路，在分治、动态规划、回溯中的侧重点不同。

- 分治算法递归地将原问题划分为多个相互独立的子问题，直至最小子问题，并在回溯中合并子问题的解，最终得到原问题的解。
- 动态规划也对问题进行递归分解，但与分治算法的主要区别是，动态规划中的子问题是相互依赖的，在分解过程中会出现许多重叠子问题。
- 回溯算法在尝试和回退中穷举所有可能的解，并通过剪枝避免不必要的搜索分支。原问题的解由一系列决策步骤构成，我们可以将每个决策步骤之前的子序列看作一个子问题。

实际上，动态规划常用来求解最优化问题，它们不仅包含重叠子问题，还具有另外两大特性：最优子结构、无后效性。

### 14.2.1 最优子结构

我们对爬楼梯问题稍作改动，使之更加适合展示最优子结构概念。

> 爬楼梯最小代价
>
> 给定一个楼梯，你每步可以上 阶或者 阶，每一阶楼梯上都贴有一个非负整数，表示你在该台阶所需要付出的代价。给定一个非负整数数组 ，其中 表示在第 个台阶需要付出的代价， 为地面（起始点）。请计算最少需要付出多少代价才能到达顶部？

若第$1$、$2$、$3$阶的代价分别为$1$、$10$、$1$，则从地面爬到第$3$阶的最小代价为$2$。

- 0，1，2，3方案，代价为$1+10+1=12$。
- 0，2，3方案，代价为$10+1=11$。
- 0，1，3方案，代价为$1+1=2$。

设$fp[i]$为爬到第$i$阶累计付出的代价，由于第$i$阶只可能从$i-1$阶或$i-2$阶走来，因此$dp[i]$只可能等于$dp[i-1]+cost[i]$或$dp[i-2]+cost[i]$。为了尽可能减少代价，我们应该选择两者中较小的那一个：
$$
dp[i]=min(dp[i-1],dp[i-2])+cost[i]
$$
这便可以引出最优子结构的含义：**原问题的最优解是从子问题的最优解构建得来的**。

本题显然具有最优子结构：我们从两个子问题最优解$dp[i-1]$和$dp[i-2]$中挑选出较优的那一个，并用它构建出原问题$dp[i]$的最优解。

那么，上一节的爬楼梯题目有没有最优子结构呢？它的目标是求解方案数量，看似是一个计数问题，但如果换一种问法：“求解最大方案数量”。我们意外地发现，**虽然题目修改前后是等价的，但最优子结构浮现出来了**：第$n$阶最大方案数量等于第$n-1$阶和第$n-2$阶最大方案数量之和。所以说，最优子结构的解释方式比较灵活，在不同问题中会有不同的含义。

根据状态转移方程，以及初始状态$dp[1]=cost[1]$和$dp[2]=cost[2]$，我们就可以得到动态规划代码。

本题也可以进行空间优化，将一维压缩至零维，使得空间复杂度从$O(n)$降至$O(1)$：

代码如下（[min_cost_climbing_stairs_dp.cpp](01_code_cpp\14_chapter_dynamic_programming\min_cost_climbing_stairs_dp.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

void printVector(const vector<int> &nums)
{
    cout << "[";
    for (size_t i = 0; i < nums.size(); i++)
    {
        cout << nums[i];
        if (i != nums.size() - 1)
            cout << ", ";
    }
    cout << "]" << endl;
}

/* 爬楼梯最小代价：动态规划 */
int minCostClimbingStairsDP(vector<int> &cost) {
    int n = cost.size() - 1;
    if (n == 1 || n == 2)
        return cost[n];
    // 初始化 dp 表，用于存储子问题的解
    vector<int> dp(n + 1);
    // 初始状态：预设最小子问题的解
    dp[1] = cost[1];
    dp[2] = cost[2];
    // 状态转移：从较小子问题逐步求解较大子问题
    for (int i = 3; i <= n; i++) {
        dp[i] = min(dp[i - 1], dp[i - 2]) + cost[i];
    }
    return dp[n];
}

/* 爬楼梯最小代价：空间优化后的动态规划 */
int minCostClimbingStairsDPComp(vector<int> &cost) {
    int n = cost.size() - 1;
    if (n == 1 || n == 2)
        return cost[n];
    int a = cost[1], b = cost[2];
    for (int i = 3; i <= n; i++) {
        int tmp = b;
        b = min(a, tmp) + cost[i];
        a = tmp;
    }
    return b;
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    vector<int> cost = {0, 1, 10, 1, 1, 1, 10, 1, 1, 10, 1};
    cout << "输入楼梯的代价列表为 ";
    printVector(cost);

    int res = minCostClimbingStairsDP(cost);
    cout << "爬完楼梯的最低代价为 " << res << endl;

    res = minCostClimbingStairsDPComp(cost);
    cout << "爬完楼梯的最低代价为 " << res << endl;

    return 0;
}

```

### 14.2.2 无后效性

无后效性是动态规划能够有效解决问题的重要特性之一，其定义为：**给定一个确定的状态，它的未来发展只与当前状态有关，而与过去经历的所有状态无关**。

以爬楼梯问题为例，给定状态$i$，它会发展出状态$i+1$和状态$i+2$，分别对应跳$1$步和跳$2$步。在做出这两种选择时，我们无须考虑状态 之前的状态，它们对状态$i$的未来没有影响。

然而，如果我们给爬楼梯问题添加一个约束，情况就不一样了。

> 带约束爬楼梯
>
> 给定一个共有$n$阶的楼梯，你每步可以上$1$阶或者$2$阶，**但不能连续两轮跳$1$阶**，请问有多少种方案可以爬到楼顶？

爬上第 阶仅剩$2$种可行方案，其中连续三次跳$1$阶的方案不满足约束条件，因此被舍弃。

- 0，2，3
- 0，1，3

在该问题中，如果上一轮是跳$1$阶上来的，那么下一轮就必须跳$2$阶。这意味着，**下一步选择不能由当前状态（当前所在楼梯阶数）独立决定，还和前一个状态（上一轮所在楼梯阶数）有关**。

不难发现，此问题已不满足无后效性，状态转移方程$dp[i]=dp[i-1]+dp[i-2]$也失效了，因为$dp[i-1]$代表本轮跳$1$阶，但其中包含了许多“上一轮是跳$1$阶上来的”方案，而为了满足约束，我们就不能将$dp[i-1]$直接计入$dp[i]$中。

为此，我们需要扩展状态定义：**状态$[i,j]$表示处在第$i$阶并且上一轮跳了$j$阶**，其中$j \in \{1,2\}$。此状态定义有效地区分了上一轮跳了$1$阶还是$2$阶，我们可以据此判断当前状态是从何而来的。

- 当上一轮跳了$1$阶时，上上一轮只能选择跳$2$阶，即$dp[i,1]$只能从$dp[i-1,2]$转移过来。
- 当上一轮跳了$2$阶时，上上一轮可选择跳$1$阶或跳$2$阶，即$dp[i,2]$可以从$dp[i-1,1]$或$dp[i-1,2]$转移过来。

该定义下，$dp[i,i]$表示状态$[i,j]$对应的方案数。此时状态转移方程为：
$$
\begin{cases}
dp[i, 1] = dp[i - 1, 2] \\
dp[i, 2] = dp[i - 2, 1] + dp[i - 2, 2]
\end{cases}
$$
最终，返回$dp[n,1]+dp[n,2]$即可，两者之和代表爬到第 阶的方案总数，代码如下（[climbing_stairs_constraint_dp.cpp](01_code_cpp\14_chapter_dynamic_programming\climbing_stairs_constraint_dp.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 带约束爬楼梯：动态规划 */
int climbingStairsConstraintDP(int n)
{
    if (n == 1 || n == 2)
    {
        return 1;
    }
    // 初始化 dp 表，用于存储子问题的解
    vector<vector<int>> dp(n + 1, vector<int>(3, 0));
    // 初始状态：预设最小子问题的解
    dp[1][1] = 1;
    dp[1][2] = 0;
    dp[2][1] = 0;
    dp[2][2] = 1;
    // 状态转移：从较小子问题逐步求解较大子问题
    for (int i = 3; i <= n; i++)
    {
        dp[i][1] = dp[i - 1][2];
        dp[i][2] = dp[i - 2][1] + dp[i - 2][2];
    }
    return dp[n][1] + dp[n][2];
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif
    int n = 9;

    int res = climbingStairsConstraintDP(n);
    cout << "爬 " << n << " 阶楼梯共有 " << res << " 种方案" << endl;
    return 0;
}

```

在上面的案例中，由于仅需多考虑前面一个状态，因此我们仍然可以通过扩展状态定义，使得问题重新满足无后效性。然而，某些问题具有非常严重的“有后效性”。

> 爬楼梯与障碍生成
>
> 给定一个共有$n$阶的楼梯，你每步可以上$1$阶或者$2$阶。**规定当爬到第$i$阶时，系统自动会在第$2i$阶上放上障碍物，之后所有轮都不允许跳到第$2i$阶上**。例如，前两轮分别跳到了第$2$、$3$阶上，则之后就不能跳到第$4$、$6$阶上。请问有多少种方案可以爬到楼顶？

在这个问题中，下次跳跃依赖过去所有的状态，因为每一次跳跃都会在更高的阶梯上设置障碍，并影响未来的跳跃。对于这类问题，动态规划往往难以解决。

实际上，许多复杂的组合优化问题（例如旅行商问题）不满足无后效性。对于这类问题，我们通常会选择使用其他方法，例如启发式搜索、遗传算法、强化学习等，从而在有限时间内得到可用的局部最优解。



## 14.3 动态规划解题思路

### 14.3.1 问题判断

通常适合用动态规划求解的要求：

- 一个问题包含重叠子问题
- 具有最优子结构
- 满足无后效性

以上要求很难从问题描述中提取，通常会放宽条件，**先观察问题是否适合使用回溯（穷举）解决**。

**适合用回溯解决的问题通常满足“决策树模型”**，这种问题可以使用树形结构来描述，其中每一个节点代表一个决策，每一条路径代表一个决策序列。

换句话说，如果问题包含明确的决策概念，并且解是通过一系列决策产生的，那么它就满足决策树模型，通常可以使用回溯来解决。

在此基础上，动态规划问题还有一些判断的“加分项”。

- 问题包含最大（小）或最多（少）等最优化描述。
- 问题的状态能够使用一个列表、多维矩阵或树来表示，并且一个状态与其周围的状态存在递推关系。

相应地，也存在一些“减分项”。

- 问题的目标是找出所有可能的解决方案，而不是找出最优解。
- 问题描述中有明显的排列组合的特征，需要返回具体的多个方案。

如果一个问题满足决策树模型，并具有较为明显的“加分项”，我们就可以假设它是一个动态规划问题，并在求解过程中验证它。

### 14.3.2 问题求解步骤

动态规划的解题流程通常遵循以下步骤：描述决策，定义状态，建立$dp$表，推导状态转移方程，确定边界条件等。

为了更形象地展示解题步骤，我们使用一个经典问题“最小路径和”来举例。

> Question
>
> 给定一个$n \times n$的二维网格 `grid` ，网格中的每个单元格包含一个非负整数，表示该单元格的代价。机器人以左上角单元格为起始点，每次只能向下或者向右移动一步zuo，直至到达右下角单元格。请返回从左上角到右下角的最小路径和。
>
> 例如：矩阵左上角1为起点，右下角2为终点
>
> [
>
> [1,3,1,5],
>
> [2,2,4,2],
>
> [5,3,2,1],
>
> [4,3,5,2]
>
> ]
>
> 给定网格的最小路径和为13。路径为1，2，2，3，2，1，2

**第一步：思考每轮的决策，定义状态，从而得到$dp$表**

本题的每一轮的决策就是从当前格子向下或向右走一步。设当前格子的行列索引为$[i,j]$，则向下或向右走一步后，索引变为$[i+1,j]$或$i,j+1$。因此，状态应包含行索引和列索引两个变量，记为$[i,j]$。

状态$[i,j]$对应的子问题为：从起始点$[0,0]$走到$[i,j]$的最小路径和，解记为$dp[i,j]$。

二维$dp$表：

> dp[0,0], dp[0,1] dp[0,2], dp[0,3]
>
> dp[1,0], dp[1,1] dp[1,2], dp[1,3]
>
> dp[2,0], dp[2,1] dp[2,2], dp[2,3]
>
> dp[3,0], dp[3,1] dp[3,2], dp[3,3]

Note：

> 动态规划和回溯过程可以描述为一个决策序列，而状态由所有决策变量构成。它应当包含描述解题进度的所有变量，其包含了足够的信息，能够用来推导出下一个状态。
>
> 每个状态都对应一个子问题，我们会定义一个$dp$表来存储所有子问题的解，状态的每个独立变量都是$dp$表的一个维度。从本质上看，$dp$表是状态和子问题的解之间的映射。

**第二步：找出最优子结构，进而推导出状态转移方程**

对于状态$[i,j]$，它只能从上边格子$[i-1mj]$和左边格子$i,j-1$转移而来。因此最优子结构为：到达$[i,j]$的最小路径和由$i,j-1$的最小路径和与$[i-1,j]$的最小路径和中较小的那一个决定。

状态转移方程：
$$
dp[i,j] = \min(dp[i-1,j], dp[i,j-1]) + grid[i,j]
$$
Note：

> 根据定义好的$dp$表，思考原问题和子问题的关系，找出通过子问题的最优解来构造原问题的最优解的方法，即最优子结构。
>
> 一旦我们找到了最优子结构，就可以使用它来构建出状态转移方程。

**第三步：确定边界条件和状态转移顺序**

在本题中，处在首行的状态只能从其左边的状态得来，处在首列的状态只能从其上边的状态得来，因此首行$i=0$和首列$j=0$是边界条件。

由于每个格子是由其左方格子和上方格子转移而来，因此我们使用循环来遍历矩阵，外循环遍历各行，内循环遍历各列。

边界条件在动态规划中用于初始化$dp$表，在搜索中用于剪枝。

状态转移顺序的核心是要保证在计算当前问题的解时，所有它依赖的更小子问题的解都已经被正确地计算出来。

根据以上分析，我们已经可以直接写出动态规划代码。然而子问题分解是一种从顶至底的思想，因此按照“暴力搜索$\rightarrow$记忆化搜索$\rightarrow$动态规划”的顺序实现更加符合思维习惯。

#### （1）方法一：暴力搜索

从状态$[i,j]$开始搜索，不断分解为更小的状态$[i-1,j]$和$[i,j-1]$，递归函数包括以下要素。

- **递归参数**：状态$[i,j]$。
- **返回值**：从$[0,0]$到$[i,j]$的最小路径和$dp[i,j]$。
- **终止条件**：当$i=0$且$j=0$时，返回代价$grid[0][0]$。
- **剪枝**：当$i \lt 0$时或$j \lt 0$时索引越界，此时返回代价$+ \infty$，代表不可行。

实现代码如下（[min_path_sum.cpp](01_code_cpp\14_chapter_dynamic_programming\min_path_sum.cpp)）：

```c++
/* 最小路径和：暴力搜索 */
int minPathSumDFS(vector<vector<int>> &grid, int i, int j)
{
    // 若为左上角单元格，则终止搜索
    if (i == 0 && j == 0)
    {
        return grid[0][0];
    }
    // 若行列索引越界，则返回 +∞ 代价
    if (i < 0 || j < 0)
    {
        return INT_MAX;
    }
    // 计算从左上角到 (i-1, j) 和 (i, j-1) 的最小路径代价
    int up = minPathSumDFS(grid, i - 1, j);
    int left = minPathSumDFS(grid, i, j - 1);
    // 返回从左上角到 (i, j) 的最小路径代价
    return min(left, up) != INT_MAX ? min(left, up) + grid[i][j] : INT_MAX;
}
```

下图给出了以$dp[2,1]$为根节点的递归树，其中包含一些重叠子问题，其数量会随着网格 `grid` 的尺寸变大而急剧增多。

从本质上看，造成重叠子问题的原因为：**存在多条路径可以从左上角到达某一单元格**。

<img src="hellAlg.assets/image-20260520170207853.png" alt="image-20260520170207853" style="zoom:67%;" />

每个状态都有向下和向右两种选择，从左上角走到右下角总共需要$m+n-2$步，所以最差时间复杂度为$O(2^{(m+n)}$，其中$m$和$n$分别为网格的行数和列数。请注意，这种计算方式未考虑临近网格边界的情况，当到达网格边界时只剩下一种选择，因此实际的路径数量会少一些。

#### （2）方法二：记忆化搜索

我们引入一个和网格 `grid` 相同尺寸的记忆列表 `mem` ，用于记录各个子问题的解，并将重叠子问题进行剪枝。代码如下（[min_path_sum.cpp](01_code_cpp\14_chapter_dynamic_programming\min_path_sum.cpp)）：

```c++
/* 最小路径和：记忆化搜索 */
int minPathSumDFSMem(vector<vector<int>> &grid,
                     vector<vector<int>> &mem,
                     int i,
                     int j)
{
    // 若为左上角单元格，则终止搜索
    if (i == 0 && j == 0)
    {
        return grid[0][0];
    }
    // 若行列索引越界，则返回 +∞ 代价
    if (i < 0 || j < 0)
    {
        return INT_MAX;
    }
    // 若已有记录，则直接返回
    if (mem[i][j] != -1)
    {
        return mem[i][j];
    }
    // 左边和上边单元格的最小路径代价
    int up = minPathSumDFSMem(grid, mem, i - 1, j);
    int left = minPathSumDFSMem(grid, mem, i, j - 1);
    // 记录并返回左上角到 (i, j) 的最小路径代价
    mem[i][j] = min(left, up) != INT_MAX ? min(left, up) + grid[i][j] : INT_MAX;
    return mem[i][j];
}
```

在引入记忆化后，所有子问题的解只需计算一次，因此时间复杂度取决于状态总数，即网格尺寸$O(mn)$。

<img src="hellAlg.assets/image-20260520170403661.png" alt="image-20260520170403661" style="zoom:50%;" />

#### （3）方法三：动态规划

基于迭代实现动态规划解法，代码如下所示（[min_path_sum.cpp](01_code_cpp\14_chapter_dynamic_programming\min_path_sum.cpp)）：

```c++
/* 最小路径和：动态规划 */
int minPathSumDP(vector<vector<int>> &grid)
{
    int n = grid.size(), m = grid[0].size();
    // 初始化 dp 表
    vector<vector<int>> dp(n, vector<int>(m));
    dp[0][0] = grid[0][0];
    // 状态转移：首行
    for (int j = 1; j < m; j++)
    {
        dp[0][j] = dp[0][j - 1] + grid[0][j];
    }
    // 状态转移：首列
    for (int i = 1; i < n; i++)
    {
        dp[i][0] = dp[i - 1][0] + grid[i][0];
    }
    // 状态转移：其余行和列
    for (int i = 1; i < n; i++)
    {
        for (int j = 1; j < m; j++)
        {
            dp[i][j] = min(dp[i][j - 1], dp[i - 1][j]) + grid[i][j];
        }
    }
    return dp[n - 1][m - 1];
}
```

动态规划其遍历了整个网格，**因此时间复杂度为**$O(nm)$。数组 `dp` 大小为$n\times m$，**因此空间复杂度为**$O(mn)$。

#### （4）空间优化

由于每个格子只与其左边和上边的格子有关，因此我们可以只用一个单行数组来实现$dp$表。

请注意，因为数组 `dp` 只能表示一行的状态，所以我们无法提前初始化首列状态，而是在遍历每行时更新它。代码如下所示（[min_path_sum.cpp](01_code_cpp\14_chapter_dynamic_programming\min_path_sum.cpp)）：

```c++
/* 最小路径和：空间优化后的动态规划 */
int minPathSumDPComp(vector<vector<int>> &grid)
{
    int n = grid.size(), m = grid[0].size();
    // 初始化 dp 表
    vector<int> dp(m);
    // 状态转移：首行
    dp[0] = grid[0][0];
    for (int j = 1; j < m; j++)
    {
        dp[j] = dp[j - 1] + grid[0][j];
    }
    // 状态转移：其余行
    for (int i = 1; i < n; i++)
    {
        // 状态转移：首列
        dp[0] = dp[0] + grid[i][0];
        // 状态转移：其余列
        for (int j = 1; j < m; j++)
        {
            dp[j] = min(dp[j - 1], dp[j]) + grid[i][j];
        }
    }
    return dp[m - 1];
}
```



#### 14.4 0-1 背包问题

背包问题是一个非常好的动态规划入门题目，是动态规划中最常见的问题形式。其具有很多变种，例如 0-1 背包问题、完全背包问题、多重背包问题等。

> Question
>
> 给定$n$个物品，第$i$个物品的重量为$wgt[i-1]$、价值为$val[i-1]$，和一个容量为$cap$的背包。每个物品只能选择一次，问在限定背包容量下能放入物品的最大价值。

由于物品编号$i$从$1$开始计数，数组索引从$0$开始计数，因此物品$i$对应重量$wgt[i-1]$和价值$val[i-1]$。下面是物品的重量和价值表格：

| 编号（$i$） | 重量（$wgt[i-1]$） | 价值（$val[i-1]$） |
| :---------- | :----------------- | :----------------- |
| 1           | 10                 | 50                 |
| 2           | 20                 | 120                |
| 3           | 30                 | 150                |
| 4           | 40                 | 210                |
| 5           | 50                 | 240                |

当$cap=50$时，最大价值为270；最优方案为将物品骗号2和3放入背包。

我们可以将 0-1 背包问题看作一个由$n$轮决策组成的过程，对于每个物体都有不放入和放入两种决策，因此该问题满足决策树模型。

该问题的目标是求解“在限定背包容量下能放入物品的最大价值”，因此较大概率是一个动态规划问题。

**第一步：思考每轮的决策，定义状态，从而得到$dp$表**

对于每个物品来说，不放入背包，背包容量不变；放入背包，背包容量减小。由此可得状态定义：当前物品编号$i$和背包容量$c$，记为$[i,c]$。

状态$i$对应的子问题为：**前$i$个物品在容量为$c$的背包中的最大价值**，记为$dp[i,c]$。

待求解的是$dp[n,cap]$，因此需要一个尺寸为$(n+1)\times (cap+1)$的二维$dp$表。

**第二步：找出最优子结构，进而推导出状态转移方程**

当我们做出物品$i$的决策后，剩余的是前$i-1$个物品决策的子问题，可分为以下两种情况。

- **不放入物品**$i$：背包容量不变，状态变化为$dp[i-1,c]$。
- **放入物品**$i$：背包容量减少$wgt[i-1]$，价值增加$val[i-1]$，状态变化为$[i-1,c-wgt[i-1]]$。

上述分析向我们揭示了本题的最优子结构：**最大价值$dp[i,c]$等于不放入物品$i$和放入物品$i$两种方案中价值更大的那一个**。由此可推导出状态转移方程：
$$
dp[i,c] = \max(dp[i-1,c], dp[i-1,c-wgt[i-1]] + val[i-1])
$$
需要注意的是，若当前物品重量$wgt[i-1]$超出剩余背包容量 ，则只能选择不放入背包。

**第三步：确定边界条件和状态转移顺序**

当无物品或背包容量为$0$时最大价值为$0$，即首列$dp[i,0]$和首行$dp[0,i]$都等于$0$。

当前状态$[i,c]$从上方的状态$[i-1,0]$和左上方的状态$[i-1,c-wgt[i-1]]$转移而来，因此通过两层循环正序遍历整个$dp$表即可。

根据以上分析，我们接下来按顺序实现暴力搜索、记忆化搜索、动态规划解法。

#### （1）方法一：暴力搜索

搜索代码包含以下要素。

- **递归参数**：状态$[i,c]$。
- **返回值**：子问题的解$dp[i,c]$。
- **终止条件**：当物品编号越界$i=0$或背包剩余容量为$0$时，终止递归并返回价值。
- **剪枝**：若当前物品重量超出背包剩余容量，则只能选择不放入背包。

代码如下（[knapsack.cpp](01_code_cpp\14_chapter_dynamic_programming\knapsack.cpp)）：

```c++
/* 0-1 背包：暴力搜索 */
int knapsackDFS(vector<int> &wgt, vector<int> &val, int i, int c)
{
    // 若已选完所有物品或背包无剩余容量，则返回价值 0
    if (i == 0 || c == 0)
    {
        return 0;
    }
    // 若超过背包容量，则只能选择不放入背包
    if (wgt[i - 1] > c)
    {
        return knapsackDFS(wgt, val, i - 1, c);
    }
    // 计算不放入和放入物品 i 的最大价值
    int no = knapsackDFS(wgt, val, i - 1, c);
    int yes = knapsackDFS(wgt, val, i - 1, c - wgt[i - 1]) + val[i - 1];
    // 返回两种方案中价值更大的那一个
    return max(no, yes);
}
```

由于每个物品都会产生不选和选两条搜索分支，因此时间复杂度为$O(2^n)$。

观察递归树，容易发现其中存在重叠子问题，例如$dp[1,10]$等。而当物品较多、背包容量较大，尤其是相同重量的物品较多时，重叠子问题的数量将会大幅增多。

#### （2）方法二：记忆化搜索

为了保证重叠子问题只被计算一次，我们借助记忆列表 `mem` 来记录子问题的解，其中 `mem[i][c]` 对应$dp[i,c]$。

引入记忆化之后，**时间复杂度取决于子问题数量**。物品编号从$1$到$n$，以及一个边界$0$情况；当前背包剩余容量从$0$到$cap$，时间复杂度为就是状态的个数，即$O((n+1)\times (cap+1))=O(n \times cap)$。实现代码如下（[knapsack.cpp](01_code_cpp\14_chapter_dynamic_programming\knapsack.cpp)）：

```c++
/* 0-1 背包：记忆化搜索 */
int knapsackDFSMem(vector<int> &wgt, vector<int> &val, vector<vector<int>> &mem, int i, int c)
{
    // 若已选完所有物品或背包无剩余容量，则返回价值 0
    if (i == 0 || c == 0)
    {
        return 0;
    }
    // 若已有记录，则直接返回
    if (mem[i][c] != -1)
    {
        return mem[i][c];
    }
    // 若超过背包容量，则只能选择不放入背包
    if (wgt[i - 1] > c)
    {
        return knapsackDFSMem(wgt, val, mem, i - 1, c);
    }
    // 计算不放入和放入物品 i 的最大价值
    int no = knapsackDFSMem(wgt, val, mem, i - 1, c);
    int yes = knapsackDFSMem(wgt, val, mem, i - 1, c - wgt[i - 1]) + val[i - 1];
    // 记录并返回两种方案中价值更大的那一个
    mem[i][c] = max(no, yes);
    return mem[i][c];
}
```

#### （3）方法三：动态规划

动态规划实质上就是在状态转移中填充$dp$表的过程，代码如下所示（[knapsack.cpp](01_code_cpp\14_chapter_dynamic_programming\knapsack.cpp)）：

```c++
/* 0-1 背包：动态规划 */
int knapsackDP(vector<int> &wgt, vector<int> &val, int cap)
{
    int n = wgt.size();
    // 初始化 dp 表
    vector<vector<int>> dp(n + 1, vector<int>(cap + 1, 0));
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        for (int c = 1; c <= cap; c++)
        {
            if (wgt[i - 1] > c)
            {
                // 若超过背包容量，则不选物品 i
                dp[i][c] = dp[i - 1][c];
            }
            else
            {
                // 不选和选物品 i 这两种方案的较大值
                dp[i][c] = max(dp[i - 1][c], dp[i - 1][c - wgt[i - 1]] + val[i - 1]);
            }
        }
    }
    return dp[n][cap];
}
```

时间复杂度和空间复杂度都由数组 `dp` 大小决定，即$O(n\times cap)$。

#### （4）空间优化

由于每个状态都只与其上一行的状态有关，因此我们可以使用两个数组滚动前进，将空间复杂度从$O(n^2)$降至$O(n)$。

每个状态都是由正上方或左上方的格子转移过来的。假设只有一个数组，当开始遍历第$i$行时，该数组存储的仍然是第$i-1$行的状态。

- 如果采取正序遍历，那么遍历到$dp[i,j]$时，左上方$dp[i-1,1]$~$dp[i-1,j-1]$值可能已经被覆盖，此时就无法得到正确的状态转移结果。
- 如果采取倒序遍历，则不会发生覆盖问题，状态转移可以正确进行。

在代码实现中，我们仅需将数组 `dp` 的第一维$i$直接删除，并且把内循环更改为倒序遍历即可（[knapsack.cpp](01_code_cpp\14_chapter_dynamic_programming\knapsack.cpp)）：

```c++
/* 0-1 背包：空间优化后的动态规划 */
int knapsackDPComp(vector<int> &wgt, vector<int> &val, int cap)
{
    int n = wgt.size();
    // 初始化 dp 表
    vector<int> dp(cap + 1, 0);
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        // 倒序遍历
        for (int c = cap; c >= 1; c--)
        {
            if (wgt[i - 1] <= c)
            {
                // 不选和选物品 i 这两种方案的较大值
                dp[c] = max(dp[c], dp[c - wgt[i - 1]] + val[i - 1]);
            }
        }
    }
    return dp[cap];
}
```



## 14.5 完全背包问题

我们先求解另一个常见的背包问题：完全背包，再了解它的一种特例：零钱兑换。

### 14.5.1 完全背包问题

> Question
>
> 给定$n$个物品，第$i$个物品的重量为$wgt[i-1]$、价值为$val[i-1]$，和一个容量为$cap$的背包。**每个物品可以重复选取**，问在限定背包容量下能放入物品的最大价值。示例如图所示。

由于物品编号$i$从$1$开始计数，数组索引从$0$开始计数，因此物品$i$对应重量$wgt[i-1]$和价值$val[i-1]$。下面是物品的重量和价值表格：

| 编号（$i$） | 重量（$wgt[i-1]$） | 价值（$val[i-1]$） |
| :---------- | :----------------- | :----------------- |
| 1           | 10                 | 50                 |
| 2           | 20                 | 120                |
| 3           | 30                 | 150                |
| 4           | 40                 | 210                |
| 5           | 50                 | 240                |

当$cap=50$时，最大价值为290；最优方案为将1个物品骗号1和两个物品编号2放入背包。

#### （1）动态规划思路

完全背包问题和0-1背包问题非常相似，**区别仅在于不限制物品的选择次数**。

- 在0-1背包问题中，每种物品只有一个，因此将物品$i$放入背包后，只能从前$i-1$个物品中选择。
- 在完全背包问题中，每种物品的数量是无限的，因此将物品$i$放入背包后，**仍可以从前$i$个物品中选择**。

在完全背包问题的规定下，状态$[i,c]$的变化分为两种情况。

- **不放入物品**$i$：与0-1背包问题相同，转移至$[i-1,c]$。
- **放入物品**$i$：与0-1背包问题不同，转移至$[i,c-wgt[i-1]]$。

从而状态转移方程变为：
$$
dp[i,c] = \max(dp[i-1,c], dp[i,c-wgt[i-1]] + val[i-1])
$$

#### （2）代码实现

对比两道题目的代码，状态转移中有一处从 变为 ，其余完全一致（[unbounded_knapsack.cpp](01_code_cpp\14_chapter_dynamic_programming\unbounded_knapsack.cpp)）：

```c++
/* 完全背包：动态规划 */
int unboundedKnapsackDP(vector<int> &wgt, vector<int> &val, int cap)
{
    int n = wgt.size();
    // 初始化 dp 表
    vector<vector<int>> dp(n + 1, vector<int>(cap + 1, 0));
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        for (int c = 1; c <= cap; c++)
        {
            if (wgt[i - 1] > c)
            {
                // 若超过背包容量，则不选物品 i
                dp[i][c] = dp[i - 1][c];
            }
            else
            {
                // 不选和选物品 i 这两种方案的较大值
                dp[i][c] = max(dp[i - 1][c], dp[i][c - wgt[i - 1]] + val[i - 1]);
            }
        }
    }
    return dp[n][cap];
}
```

#### （3）空间优化

由于当前状态是从左边和上边的状态转移而来的，**因此空间优化后应该对$dp$表中的每一行进行正序遍历**。

这个遍历顺序与 0-1 背包正好相反。

代码实现比较简单，仅需将数组 `dp` 的第一维删除（[unbounded_knapsack.cpp](01_code_cpp\14_chapter_dynamic_programming\unbounded_knapsack.cpp)）：

```c++
/* 完全背包：空间优化后的动态规划 */
int unboundedKnapsackDPComp(vector<int> &wgt, vector<int> &val, int cap)
{
    int n = wgt.size();
    // 初始化 dp 表
    vector<int> dp(cap + 1, 0);
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        for (int c = 1; c <= cap; c++)
        {
            if (wgt[i - 1] > c)
            {
                // 若超过背包容量，则不选物品 i
                dp[c] = dp[c];
            }
            else
            {
                // 不选和选物品 i 这两种方案的较大值
                dp[c] = max(dp[c], dp[c - wgt[i - 1]] + val[i - 1]);
            }
        }
    }
    return dp[cap];
}
```

### 14.5.2 零钱兑换问题

背包问题是一大类动态规划问题的代表，其拥有很多变种，例如零钱兑换问题。

> Question
>
> 给定$n$种硬币，第$i$种硬币的面值为$consions[i-1]$，目标金额为$amt$，**每种硬币可以重复选取**，问能够凑出目标金额的最少硬币数量。如果无法凑出目标金额，则返回$-1$。

#### （1）动态规划思路

**零钱兑换可以看作完全背包问题的一种特殊情况**，两者具有以下联系与不同点。

- 两道题可以相互转换，“物品”对应“硬币”、“物品重量”对应“硬币面值”、“背包容量”对应“目标金额”。
- 优化目标相反，完全背包问题是要最大化物品价值，零钱兑换问题是要最小化硬币数量。
- 完全背包问题是求“不超过”背包容量下的解，零钱兑换是求“恰好”凑到目标金额的解。

**第一步：思考每轮的决策，定义状态，从而得到$dp$表**

状态$[i,a]$对应的子问题为：**前$i$种硬币能够凑出金额$a$的最少硬币数量**，记为$dp[i,a]$。

二维$dp$表的尺寸为$(n+1)\times (amt+1)$。

**第二步：找出最优子结构，进而推导出状态转移方程**

本题与完全背包问题的状态转移方程存在以下两点差异。

- 本题要求最小值，因此需将运算符$\max()$更改为$\min()$。
- 优化主体是硬币数量而非商品价值，因此在选中硬币时执行$+1$即可。

$$
dp[i,a] = \min(dp[i-1,a], dp[i,a-coins[i-1]] + 1)
$$

**第三步：确定边界条件和状态转移顺序**

当目标金额为$0$时，凑出它的最少硬币数量为$0$，即首列所有$dp[i,0]$都等于$0$。

当无硬币时，**无法凑出任意$\gt 0$的目标金额**，即是无效解。为使状态转移方程中的$\min$函数能够识别并过滤无效解，我们考虑使用$+\infty$来表示它们，即令首行所有$dap[0,a]$都等于$+\infty$。

#### （2）代码实现

大多数编程语言并未提供$+\infty$变量，只能使用整型 `int` 的最大值来代替。而这又会导致大数越界：状态转移方程中的$+1$操作可能发生溢出。

为此，我们采用数字$amt+1$来表示无效解，因为凑出$amt$的硬币数量最多为$amt$。最后返回前，判断$d[n,amt]$是否等于$amt+1$，若是则返回$-1$，代表无法凑出目标金额。代码如下所示（[coin_change.cpp](01_code_cpp\14_chapter_dynamic_programming\coin_change.cpp)）：

```c++
/* 零钱兑换：动态规划 */
int coinChangeDP(vector<int> &coins, int amt)
{
    int n = coins.size();
    int MAX = amt + 1;
    // 初始化 dp 表
    vector<vector<int>> dp(n + 1, vector<int>(amt + 1, 0));
    // 状态转移：首行首列
    for (int a = 1; a <= amt; a++)
    {
        dp[0][a] = MAX;
    }
    // 状态转移：其余行和列
    for (int i = 1; i <= n; i++)
    {
        for (int a = 1; a <= amt; a++)
        {
            if (coins[i - 1] > a)
            {
                // 若超过目标金额，则不选硬币 i
                dp[i][a] = dp[i - 1][a];
            }
            else
            {
                // 不选和选硬币 i 这两种方案的较小值
                dp[i][a] = min(dp[i - 1][a], dp[i][a - coins[i - 1]] + 1);
            }
        }
    }
    return dp[n][amt] != MAX ? dp[n][amt] : -1;
}
```

#### （3）空间优化

零钱兑换的空间优化的处理方式和完全背包问题一致（[coin_change.cpp](01_code_cpp\14_chapter_dynamic_programming\coin_change.cpp)）：

```c++
/* 零钱兑换：空间优化后的动态规划 */
int coinChangeDPComp(vector<int> &coins, int amt)
{
    int n = coins.size();
    int MAX = amt + 1;
    // 初始化 dp 表
    vector<int> dp(amt + 1, MAX);
    dp[0] = 0;
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        for (int a = 1; a <= amt; a++)
        {
            if (coins[i - 1] > a)
            {
                // 若超过目标金额，则不选硬币 i
                dp[a] = dp[a];
            }
            else
            {
                // 不选和选硬币 i 这两种方案的较小值
                dp[a] = min(dp[a], dp[a - coins[i - 1]] + 1);
            }
        }
    }
    return dp[amt] != MAX ? dp[amt] : -1;
}
```

### 14.5.3 零钱兑换问题II

> Question
>
> 给定$n$种硬币，第$i$种硬币的面值为$coins[i-1]$，目标金额为$amt$，每种硬币可以重复选取，**问凑出目标金额的硬币组合数量**。
>
> 例如：

#### （1）动态规划思路

相比于上一题，本题目标是求组合数量，因此子问题变为：**前$i$种硬币能够凑出金额$a$的组合数量**。而$dp$表仍然是尺寸为$(n+1)\times (amt +1)$的二维矩阵。

当前状态的组合数量等于不选当前硬币与选当前硬币这两种决策的组合数量之和。状态转移方程为：
$$
dp[i,a]=dp[i-1,a]+dp[i-1,a-coins[i-1]]
$$
当目标金额为$0$时，无须选择任何硬币即可凑出目标金额，因此应将首列所有$dp[i,0]$都初始化为$1$。当无硬币时，无法凑出任何$\gt 0$的目标金额，因此首行所有$dp[0,a]$都等于$0$。

#### （2）代码实现

代码如下（[coin_change_ii.cpp](01_code_cpp\14_chapter_dynamic_programming\coin_change_ii.cpp)）：

```c++
/* 零钱兑换 II：动态规划 */
int coinChangeIIDP(vector<int> &coins, int amt)
{
    int n = coins.size();
    // 初始化 dp 表
    vector<vector<int>> dp(n + 1, vector<int>(amt + 1, 0));
    // 初始化首列
    for (int i = 0; i <= n; i++)
    {
        dp[i][0] = 1;
    }
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        for (int a = 1; a <= amt; a++)
        {
            if (coins[i - 1] > a)
            {
                // 若超过目标金额，则不选硬币 i
                dp[i][a] = dp[i - 1][a];
            }
            else
            {
                // 不选和选硬币 i 这两种方案之和
                dp[i][a] = dp[i - 1][a] + dp[i][a - coins[i - 1]];
            }
        }
    }
    return dp[n][amt];
}
```

#### （3）空间优化

空间优化处理方式相同，删除硬币维度即可（[coin_change_ii.cpp](01_code_cpp\14_chapter_dynamic_programming\coin_change_ii.cpp)）：

```c++
/* 零钱兑换 II：空间优化后的动态规划 */
int coinChangeIIDPComp(vector<int> &coins, int amt)
{
    int n = coins.size();
    // 初始化 dp 表
    vector<int> dp(amt + 1, 0);
    dp[0] = 1;
    // 状态转移
    for (int i = 1; i <= n; i++)
    {
        for (int a = 1; a <= amt; a++)
        {
            if (coins[i - 1] > a)
            {
                // 若超过目标金额，则不选硬币 i
                dp[a] = dp[a];
            }
            else
            {
                // 不选和选硬币 i 这两种方案之和
                dp[a] = dp[a] + dp[a - coins[i - 1]];
            }
        }
    }
    return dp[amt];
}
```



## 14.6 编辑距离问题

**编辑距离**，也称 Levenshtein 距离，指两个字符串之间互相转换的最少修改次数，通常用于在信息检索和自然语言处理中度量两个序列的相似度。

> Question
>
> 输入两个字符串$s$和$l$，返回将$s$转换为$l$所需的最少编辑步数。
>
> 你可以在一个字符串中进行三种编辑操作：插入一个字符、删除一个字符、将字符替换为任意一个字符。

将 `kitten` 转换为 `sitting` 需要编辑 3 步，包括 2 次替换操作与 1 次添加操作。首字母k替换为s，字母e替换为i，最后添加一个字母g。

将 `hello` 转换为 `algo` 需要 3 步，包括 2 次替换操作和 1 次删除操作。删除字母h，字母e替换为字母a，第二个字母l替换为字母g。

**编辑距离问题可以很自然地用决策树模型来解释**。字符串对应树节点，一轮决策（一次编辑操作）对应树的一条边。

在不限制操作的情况下，每个节点都可以派生出许多条边，每条边对应一种操作，这意味着从 `hello` 转换到 `algo` 有许多种可能的路径。

从决策树的角度看，本题的目标是求解节点 `hello` 和节点 `algo` 之间的最短路径。

#### （1）动态规划思路

**第一步：思考每轮的决策，定义状态，从而得到$dp$表**

每一轮的决策是对字符串$s$进行一次编辑操作。

我们希望在编辑操作的过程中，问题的规模逐渐缩小，这样才能构建子问题。设字符串$s$和$t$的长度分别为$m$和$n$，我们先考虑两字符串尾部的字符$s[n-1]$和$t[m-1]$。

- 若$s[n-1]$和$t[m-1]$相同，我们可以跳过它们，直接考虑$s[n-2]$和$t[n-2]$。
- 若$s[n-1]$和$t[m-1]$不同，我们需要对$s$进行一次编辑（插入、删除、替换），使得两字符串尾部的字符相同，从而可以跳过它们，考虑规模更小的问题。

也就是说，我们在字符串$s$中进行的每一轮决策（编辑操作），都会使得$s$和$t$中剩余的待匹配字符发生变化。因此，状态为当前在$s$和$t$中考虑的第$i$和第$j$个字符，记为$[i,j]$。

状态$[i,j]$对应的子问题：**将$s$的前$i$个字符更改为$t$的前$j$个字符所需的最少编辑步数**。

至此，得到一个尺寸为$(i+1)\times (j+1)$的二维$dp$表。

**第二步：找出最优子结构，进而推导出状态转移方程**

考虑子问题$dp[i,j]$，其对应的两个字符串的尾部字符为$s[i-1]$和$t[i-1]$，可根据不同编辑操作分为三种情况。

- 在$s[i-1]$之后添加$t[j-1]$，则剩余子问题$dp[i,j-1]$。
- 删除$s[i-1]$，则剩余子问题$dp[i-1,j]$。
- 将$s[i-1]$替换为$t[j-1]$，则剩余子问题$dp[i-1,j-1]$。

根据以上分析，可得最优子结构：$dp[i,j]$的最少编辑步数等于$dp[i,j-1]$、$dp[i-1,j]$、$dp[i-1,j-1]$三者中的最少编辑步数，再加上本次的编辑步数$1$。对应的状态转移方程为：
$$
dp[i,j]=\min(dp[i,j-1],dp[i-1,j],dp[i-1,j-1])+1
$$
请注意，**当$s[i-1]$和$t[j-1]$相同时，无须编辑当前字符**，这种情况下的状态转移方程为：
$$
dp[i,j]=dp[i-1,j-1]
$$
**第三步：确定边界条件和状态转移顺序**

当两字符串都为空时，编辑步数为 ，即$dp[0,0]=0$。

当$s$为空但$t$不为空时，最少编辑步数等于$t$的长度，即首行$dp[0,j]=j$。

当$s$不为空但$t$为空时，最少编辑步数等于$s$的长度，即首列$dp[i,0]=i$ 。

观察状态转移方程，解$dp[i,j]$依赖左方、上方、左上方的解，因此通过两层循环正序遍历整个$dp$表即可。

#### （2）代码实现

代码如下所示（[edit_distance.cpp](01_code_cpp\14_chapter_dynamic_programming\edit_distance.cpp)）：

```c++
/* 编辑距离：动态规划 */
int editDistanceDP(string s, string t) {
    int n = s.length(), m = t.length();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    // 状态转移：首行首列
    for (int i = 1; i <= n; i++) {
        dp[i][0] = i;
    }
    for (int j = 1; j <= m; j++) {
        dp[0][j] = j;
    }
    // 状态转移：其余行和列
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) {
                // 若两字符相等，则直接跳过此两字符
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                // 最少编辑步数 = 插入、删除、替换这三种操作的最少编辑步数 + 1
                dp[i][j] = min(min(dp[i][j - 1], dp[i - 1][j]), dp[i - 1][j - 1]) + 1;
            }
        }
    }
    return dp[n][m];
}
```

编辑距离问题的状态转移过程与背包问题非常类似，都可以看作填写一个二维网格的过程。

#### （3）空间优化

由于$dp[i,j]$是由上方$dp[i-1,j]$、左方$dp[i,j-1]$、左上方$dp[i-1,j-1]$转移而来的，而正序遍历会丢失左上方$dp[i-1,j-1]$，倒序遍历无法提前构建$dp[i,j-1]$，因此两种遍历顺序都不可取。

为此，我们可以使用一个变量 `leftup` 来暂存左上方的解$dp[i-1,j-1]$，从而只需考虑左方和上方的解。此时的情况与完全背包问题相同，可使用正序遍历。代码如下所示（[edit_distance.cpp](01_code_cpp\14_chapter_dynamic_programming\edit_distance.cpp)）：

```c++
/* 编辑距离：空间优化后的动态规划 */
int editDistanceDPComp(string s, string t)
{
    int n = s.length(), m = t.length();
    vector<int> dp(m + 1, 0);
    // 状态转移：首行
    for (int j = 1; j <= m; j++)
    {
        dp[j] = j;
    }
    // 状态转移：其余行
    for (int i = 1; i <= n; i++)
    {
        // 状态转移：首列
        int leftup = dp[0]; // 暂存 dp[i-1, j-1]
        dp[0] = i;
        // 状态转移：其余列
        for (int j = 1; j <= m; j++)
        {
            int temp = dp[j];
            if (s[i - 1] == t[j - 1])
            {
                // 若两字符相等，则直接跳过此两字符
                dp[j] = leftup;
            }
            else
            {
                // 最少编辑步数 = 插入、删除、替换这三种操作的最少编辑步数 + 1
                dp[j] = min(min(dp[j - 1], dp[j]), leftup) + 1;
            }
            leftup = temp; // 更新为下一轮的 dp[i-1, j-1]
        }
    }
    return dp[m];
}
```



# 第15章 贪心

## 15.1 贪心算法

**贪心算法（greedy algorithm）**是一种常见的解决优化问题的算法，其基本思想是在问题的每个决策阶段，都选择当前看起来最优的选择，即贪心地做出局部最优的决策，以期获得全局最优解。贪心算法简洁且高效，在许多实际问题中有着广泛的应用。

贪心算法和动态规划都常用于解决优化问题。它们之间存在一些相似之处，比如都依赖最优子结构性质，但工作原理不同。

- 动态规划会根据之前阶段的所有决策来考虑当前决策，并使用过去子问题的解来构建当前子问题的解。
- 贪心算法不会考虑过去的决策，而是一路向前地进行贪心选择，不断缩小问题范围，直至问题被解决。

我们先通过例题“零钱兑换”了解贪心算法的工作原理。

> Question
>
> 给定$n$种硬币，第$i$种硬币的面值为$consions[i-1]$，目标金额为$amt$，**每种硬币可以重复选取**，问能够凑出目标金额的最少硬币数量。如果无法凑出目标金额，则返回$-1$。

给定目标金额，**我们贪心地选择不大于且最接近它的硬币**，不断循环该步骤，直至凑出目标金额为止。

实现代码如下所示（[coin_change_greedy.cpp](01_code_cpp\15_chapter_greedy\coin_change_greedy.cpp)）：

```c++
/* 零钱兑换：贪心 */
int coinChangeGreedy(vector<int> &coins, int amt)
{
    // 假设 coins 列表有序
    int i = coins.size() - 1;
    int count = 0;
    // 循环进行贪心选择，直到无剩余金额
    while (amt > 0)
    {
        // 找到小于且最接近剩余金额的硬币
        while (i > 0 && coins[i] > amt)
        {
            i--;
        }
        // 选择 coins[i]
        amt -= coins[i];
        count++;
    }
    // 若未找到可行方案，则返回 -1
    return amt == 0 ? count : -1;
}
```

### 15.1.1  贪心算法的优点与局限性

**贪心算法不仅操作直接、实现简单，而且通常效率也很高**。在以上代码中，记硬币最小面值为$\min(coins)$，则贪心选择最多循环$amt/min(coins)$次，时间复杂度为$O(amt/min(coins))$。这比动态规划解法的时间复杂度$O(n\times amt)$小了一个数量级。

然而，**对于某些硬币面值组合，贪心算法并不能找到最优解**。

- **正例**$coins=[1,5,10,20,50,100]$：在该硬币组合下，给定任意$amt$，贪心算法都可以找到最优解。
- **反例**$coins=[1,20,50]$：假设$amt=60$，贪心算法只能找到$50+1\times 10$的兑换组合，共计$11$枚硬币，但动态规划可以找到最优解$20+20+20$，仅需$3$枚硬币。
- **反例**$coins=[1,49,50]$：假设$amt=98$，贪心算法只能找到$50+1\times 48$的兑换组合，共计$49$枚硬币，但动态规划可以找到最优解$49+49$，仅需$2$枚硬币。

也就是说，对于零钱兑换问题，贪心算法无法保证找到全局最优解，并且有可能找到非常差的解。它更适合用动态规划解决。

一般情况下，贪心算法的适用情况分以下两种。

- **可以保证找到最优解**：贪心算法在这种情况下往往是最优选择，因为它往往比回溯、动态规划更高效。
- **可以找到近似最优解**：贪心算法在这种情况下也是可用的。对于很多复杂问题来说，寻找全局最优解非常困难，能以较高效率找到次优解也是非常不错的。

### 15.1.2 贪心算法特性

相较于动态规划，贪心算法的使用条件更加苛刻，其主要关注问题的两个性质。

- **贪心选择性质**：只有当局部最优选择始终可以导致全局最优解时，贪心算法才能保证得到最优解。
- **最优子结构**：原问题的最优解包含子问题的最优解。

一些问题的最优子结构并不明显，但仍然可使用贪心算法解决。

我们主要探究贪心选择性质的判断方法。虽然它的描述看上去比较简单，**但实际上对于许多问题，证明贪心选择性质并非易事**。

### 15.1.3 贪心算法解题步骤

贪心问题的解决流程大体可分为以下三步。

- **问题分析**：梳理与理解问题特性，包括状态定义、优化目标和约束条件等。这一步在回溯和动态规划中都有涉及。
- **确定贪心策略**：确定如何在每一步中做出贪心选择。这个策略能够在每一步减小问题的规模，并最终解决整个问题。
- **正确性证明**：通常需要证明问题具有贪心选择性质和最优子结构。这个步骤可能需要用到数学证明，例如归纳法或反证法等。

确定贪心策略是求解问题的核心步骤，但实施起来可能并不容易，主要有以下原因。

- **不同问题的贪心策略的差异较大**。对于许多问题来说，贪心策略比较浅显，我们通过一些大概的思考与尝试就能得出。而对于一些复杂问题，贪心策略可能非常隐蔽，这种情况就非常考验个人的解题经验与算法能力了。
- **某些贪心策略具有较强的迷惑性**。当我们满怀信心设计好贪心策略，写出解题代码并提交运行，很可能发现部分测试样例无法通过。这是因为设计的贪心策略只是“部分正确”的，上文介绍的零钱兑换就是一个典型案例。

为了保证正确性，我们应该对贪心策略进行严谨的数学证明，**通常需要用到反证法或数学归纳法**。

然而，正确性证明也很可能不是一件易事。如若没有头绪，**我们通常会选择面向测试用例进行代码调试**，一步步修改与验证贪心策略。

### 15.1.4 贪心算法典型例题

- **硬币找零问题**
- **区间调度问题**：假设你有一些任务，每个任务在一段时间内进行，你的目标是完成尽可能多的任务。如果每次都选择结束时间最早的任务，那么贪心算法就可以得到最优解。
- **分数背包问题**：给定一组物品和一个载重量，你的目标是选择一组物品，使得总重量不超过载重量，且总价值最大。如果每次都选择性价比最高（价值 / 重量）的物品，那么贪心算法在一些情况下可以得到最优解。
- **股票买卖问题**：给定一组股票的历史价格，你可以进行多次买卖，但如果你已经持有股票，那么在卖出之前不能再买，目标是获取最大利润。
- **霍夫曼编码**：霍夫曼编码是一种用于无损数据压缩的贪心算法。通过构建霍夫曼树，每次选择出现频率最低的两个节点合并，最后得到的霍夫曼树的带权路径长度（编码长度）最小。
- **Dijkstra 算法**：它是一种解决给定源顶点到其余各顶点的最短路径问题的贪心算法。



## 15.2 分数背包问题

> Question
>
> 给定$n$个物品，第$i$个物品的重量为$wgt[i-1]$、价值为$val[i-1]$，和一个容量为$cap$的背包。每个物品只能选择一次，**但可以选择物品的一部分，价值根据选择的重量比例计算**，问在限定背包容量下背包中物品的最大价值。

分数背包问题和 0-1 背包问题整体上非常相似，状态包含当前物品$i$和容量$c$，目标是求限定背包容量下的最大价值。

不同点在于，本题允许只选择物品的一部分。**我们可以对物品任意地进行切分，并按照重量比例来计算相应价值**。

- 对于物品$i$，它在单位重量下的价值为$val[i-1]/wgt[i-1]$，简称单位价值。
- 假设放入一部分物品$i$，重量为$w$，则背包增加的价值为$w \times val[i-1]/wgt[i-1]$。

#### （1）贪心策略确定

最大化背包内物品总价值，**本质上是最大化单位重量下的物品价值**。由此便可推理出的贪心策略。

- 将物品按照单位价值从高到低进行排序。
- 遍历所有物品，**每轮贪心地选择单位价值最高的物品**。
- 若剩余背包容量不足，则使用当前物品的一部分填满背包。

#### （2）代码实现

我们建立了一个物品类 `Item` ，以便将物品按照单位价值进行排序。循环进行贪心选择，当背包已满时跳出并返回解（[fractional_knapsack.cpp](01_code_cpp\15_chapter_greedy\fractional_knapsack.cpp)）：

```c++
/* 分数背包：贪心 */
double fractionalKnapsack(vector<int> &wgt, vector<int> &val, int cap)
{
    // 创建物品列表，包含两个属性：重量、价值
    vector<Item> items;
    for (int i = 0; i < wgt.size(); i++)
    {
        items.push_back(Item(wgt[i], val[i]));
    }
    // 按照单位价值 item.v / item.w 从高到低进行排序
    sort(items.begin(), items.end(), [](Item &a, Item &b)
         { return (double)a.v / a.w > (double)b.v / b.w; });
    // 循环贪心选择
    double res = 0;
    for (auto &item : items)
    {
        if (item.w <= cap)
        {
            // 若剩余容量充足，则将当前物品整个装进背包
            res += item.v;
            cap -= item.w;
        }
        else
        {
            // 若剩余容量不足，则将当前物品的一部分装进背包
            res += (double)item.v / item.w * cap;
            // 已无剩余容量，因此跳出循环
            break;
        }
    }
    return res;
}
```

除排序之外，在最差情况下，需要遍历整个物品列表，**因此时间复杂度为**$O(n)$，其中$n$为物品数量。

由于初始化了一个 `Item` 对象列表，**因此空间复杂度为**$O(n)$。

#### （3）正确性证明

采用反证法。假设物品$x$是单位价值最高的物品，使用某算法求得最大价值为 `res` ，但该解中不包含物品$x$。

现在从背包中拿出单位重量的任意物品，并替换为单位重量的物品$x$。由于物品$x$的单位价值最高，因此替换后的总价值一定大于 `res` 。**这与 `res` 是最优解矛盾，说明最优解中必须包含物品$x$** 。

对于该解中的其他物品，我们也可以构建出上述矛盾。总而言之，**单位价值更大的物品总是更优选择**，这说明贪心策略是有效的。

如果将物品重量和物品单位价值分别看作一张二维图表的横轴和纵轴，则分数背包问题可转化为“求在有限横轴区间下围成的最大面积”。这个类比可以帮助我们从几何角度理解贪心策略的有效性。



## 15.3 最大容量问题

> Question
>
> 输入一个数组$ht$，其中的每个元素代表一个垂直隔板的高度。数组中的任意两个隔板，以及它们之间的空间可以组成一个容器。
>
> 容器的容量等于高度和宽度的乘积（面积），其中高度由较短的隔板决定，宽度是两个隔板的数组索引之差。
>
> 请在数组中选择两个隔板，使得组成的容器的容量最大，返回最大容量。

容器由任意两个隔板围成，**因此本题的状态为两个隔板的索引，记为**$[i,j]$。

根据题意，容量等于高度乘以宽度，其中高度由短板决定，宽度是两隔板的数组索引之差。设容量为$cap[i,j]$，则可得计算公式：
$$
cap[i,j]=\min(ht[i],ht[j])\times(j-i)
$$
设数组长度为$n$，两个隔板的组合数量（状态总数）为$C_n^2 = \frac{n(n-1)}{2}$个。最直接地，**我们可以穷举所有状态**，从而求得最大容量，时间复杂度为$O(n^2)$。

#### （1）贪心策略确定

这道题还有更高效率的解法。现选取一个状态$[i,j]$，其满足索引$i<j$且高度$h[i]<h[j]$，即$i$为短板、$j$为长板。

**若此时将长板$i$向短板$j$靠近，则容量一定变小**。这是因为在移动长板$j$后，宽度$j-i$肯定变小；而高度由短板决定，因此高度只可能不变（$i$仍为短板）或变小（移动后的$j$成为短板）。

反向思考，**我们只有向内收缩短板$i$，才有可能使容量变大**。因为虽然宽度一定变小，**但高度可能会变大**（移动后的短板$i$可能会变长）。

由此便可推出本题的贪心策略：初始化两指针，使其分列容器两端，每轮向内收缩短板对应的指针，直至两指针相遇。

- 初始状态下，指针$i$和$j$分列数组两端。
- 计算当前状态的容量$cap[i,j]$，并更新最大容量。
- 比较板$i$和板$j4的高度，并将短板向内移动一格。
- 循环执行第二个和第三个步骤，直至$i$和$j$相遇时结束。

#### （2）代码实现

代码循环最多 轮，**因此时间复杂度为**$O(n)$。

变量$i$、$j$、$res$使用常数大小的额外空间，**因此空间复杂度为**$O(1)$。

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
using namespace std;

/* 最大容量：贪心 */
int maxCapacity(vector<int> &ht)
{
    // 初始化 i, j，使其分列数组两端
    int i = 0, j = ht.size() - 1;
    // 初始最大容量为 0
    int res = 0;
    // 循环贪心选择，直至两板相遇
    while (i < j)
    {
        // 更新最大容量
        int cap = min(ht[i], ht[j]) * (j - i);
        res = max(res, cap);
        // 向内移动短板
        if (ht[i] < ht[j])
        {
            i++;
        }
        else
        {
            j--;
        }
    }
    return res;
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    vector<int> ht = {3, 8, 5, 2, 7, 7, 3, 4};
    // 贪心算法
    int res = maxCapacity(ht);
    cout << "最大容量为 " << res << endl;

    return 0;
}

```

#### （3）正确性证明

之所以贪心比穷举更快，是因为每轮的贪心选择都会“跳过”一些状态。

比如在状态$cap[i,j]$下，$i$为短板、$j$为长板。若贪心地将短板$i$向内移动一格，即从$cap[0,7]$跳转到$cap[1,7]$，会导致一些状态被“跳过”。**这意味着之后无法验证这些状态的容量大小**。

跳过的状态有$cap[0,6]$、$cap[0,5]$、$cap[0,4]$、$cap[0,3]$、$cap[0,2]$、$cap[0,1]$。

**这些被跳过的状态实际上就是将长板$j$向内移动的所有状态**。前面我们已经证明内移长板一定会导致容量变小。也就是说，被跳过的状态都不可能是最优解，**跳过它们不会导致错过最优解**。

以上分析说明，移动短板的操作是“安全”的，贪心策略是有效的。



#### 15.4 最大切分乘积问题

> Question
>
> 给定一个正整数 ，将其切分为至少两个正整数的和，求切分后所有整数的乘积最大是多少？

假设我们将 切分为$m$个整数因子，其中第$i$个因子记为$n_i$，即
$$
n = \sum_{i=1}^{m} n_i
$$
本题的目标是求得所有整数因子的最大乘积，即
$$
\max(\prod_{i=1}^{m} n_i)
$$
我们需要思考的是：切分数量$m$应该多大，每个$n_i$应该是多少？

#### （1）贪心策略确定

根据经验，两个整数的乘积往往比它们的加和更大。假设从$n$中分出一个因子$2$，则它们的乘积为$2(n-2)$。我们将该乘积与$n$作比较：
$$
\begin{align*}
2(n - 2) &\geq n \\
2n - n - 4 &\geq 0 \\
n &\geq 4
\end{align*}
$$
当$n\ge 4$时，切分出一个$2$后乘积会变大，**这说明大于等于$4$的整数都应该被切分**。

**贪心策略一**：如果切分方案中包含$\ge 4$的因子，那么它就应该被继续切分。最终的切分方案只应出现$1$、$2$、$3$这三种因子。

接下来思考哪个因子是最优的。在$1$、$2$、$3$这三个因子中，显然$1$是最差的，因为$1\times(n-1)\le n$恒成立，即切分出$1$反而会导致乘积减小。

当$n=6$时，有$3\times 3 \gt 2\times 2 \times 2$。**这意味着切分出$3$比切分出$2$更优**。

**贪心策略二**：在切分方案中，最多只应存在两个$2$。因为三个$2$总是可以替换为两个$2$，从而获得更大的乘积。

综上所述，可推理出以下贪心策略。

- 输入整数$n$，从其不断地切分出因子$3$，直至余数为$0$、$1$、$2$。
- 当余数为$0$时，代表$n$是$3$的倍数，因此不做任何处理。
- 当余数为$2$时，不继续划分，保留。
- 当余数为$1$时，由于$2\times 2 \gt 1 \times 3$，因此应将最后一个$3$替换为$2$。

#### （2）代码实现

我们无须通过循环来切分整数，而可以利用向下整除运算得到$3$的个数$a$，用取模运算得到余数$b$，此时有：
$$
n=3a+b
$$
请注意，对于$n \le 3$的边界情况，必须拆分出一个$1$，乘积为$1\times (n-1)$。

代码如下（[max_product_cutting.cpp](01_code_cpp\15_chapter_greedy\max_product_cutting.cpp)）：

```c++
#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

/* 最大切分乘积：贪心 */
int maxProductCutting(int n)
{
    // 当 n <= 3 时，必须切分出一个 1
    if (n <= 3)
    {
        return 1 * (n - 1);
    }
    // 贪心地切分出 3 ，a 为 3 的个数，b 为余数
    int a = n / 3;
    int b = n % 3;
    if (b == 1)
    {
        // 当余数为 1 时，将一对 1 * 3 转化为 2 * 2
        return (int)pow(3, a - 1) * 2 * 2;
    }
    if (b == 2)
    {
        // 当余数为 2 时，不做处理
        return (int)pow(3, a) * 2;
    }
    // 当余数为 0 时，不做处理
    return (int)pow(3, a);
}

/* Driver Code */
int main()
{
#ifdef _WIN32
    // 设置控制台输出编码为 UTF-8，以正确显示中文
    // #define CP_UTF8 65001
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n = 58;

    // 贪心算法
    int res = maxProductCutting(n);
    cout << "最大切分乘积为" << res << endl;

    return 0;
}

```

**时间复杂度取决于编程语言的幂运算的实现方法**。C 语言库的 `pow()` 函数，其执行浮点取幂，时间复杂度为$O(1)$。

变量$a$和$b$使用常数大小的额外空间，**因此空间复杂度为**$O(1)$。

#### （3）正确性证明

使用反证法，只分析$n\ge 4$的情况。

- **所有因子**$\le 3$：假设最优切分方案中存在$\ge 4$的因子 ，那么一定可以将其继续划分为$2(n-2)$，从而获得更大（或相等）的乘积。这与假设矛盾。
- **切分方案不包含**$1$：假设最优切分方案中存在一个因子$1$，那么它一定可以合并入另外一个因子中，以获得更大的乘积。这与假设矛盾。
- **切分方案最多包含两个** ：假设最优切分方案中包含三个$2$，那么一定可以替换为两个$3$，乘积更大。这与假设矛盾。

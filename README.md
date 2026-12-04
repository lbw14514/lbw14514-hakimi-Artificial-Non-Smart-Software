# hakimi

七语言命令行小玩具 输入一个数量 打印加上 114514 后的结果 再学你说话

作者 雾雨卢本伟

> 纯娱乐 无实际功能 出错自负

# 第一部分 普通使用者

## 这是什么

一个菜单式命令行小程序 提供七种界面语言 两个功能 加法梗与复读机 不联网 不读写任何文件

`114514` 是网络梗 不是业务值 加法只是把输入原样加上这个数

## 构建

需要 C++17 编译器 二选一

```bash
# 用 CMake
cmake -S . -B build
cmake --build build

# 或者直接编译单文件
g++ -std=c++17 -o hakimi hakimi.cpp
```

## 运行

```bash
./build/hakimi
```

支持管道输入 例如

```bash
printf '1\n1\n5\n\n3\n' | ./build/hakimi
```

输入顺序是 语言编号 功能编号 数量 回车返回 退出

## 许可

MIT 见 [LICENSE](LICENSE)

来自中国神秘力量

# 第二部分 开发者

构建细节 目录结构 代码约束与测试方式见 [DEVELOPER.md](DEVELOPER.md)

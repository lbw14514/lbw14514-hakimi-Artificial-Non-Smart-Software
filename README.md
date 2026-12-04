# hakimi

多语言命令行小玩具 输入数量打印 114514 并学你说话

> 纯娱乐 无实际功能

## 构建

需要 CMake 3.15 以上和 C++17 编译器

```bash
cmake -S . -B build
cmake --build build
```

## 运行

```bash
./build/hakimi
```

支持管道输入 例如

```bash
printf '1\n1\n5\n\n3\n' | ./build/hakimi
```

菜单有 7 种语言 功能是加法梗和复读机

## 许可

MIT

来自中国神秘力量

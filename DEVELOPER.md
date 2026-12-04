# hakimi 开发说明

面向要改代码的人 普通使用看 [README.md](README.md)

作者 雾雨卢本伟

## 目录结构

| 路径 | 内容 |
| --- | --- |
| `hakimi.cpp` | 单文件源 语言菜单 文案表 加法梗 复读机 |
| `CMakeLists.txt` | CMake 3.15 C++17 开 `-Wall -Wextra` |
| `tests/smoke.sh` | 两条冒烟用例 加法结果与复读回显 同时断言退出码 0 |
| `.github/workflows/ci.yml` | ubuntu 上 `-Werror` 编译后跑冒烟 |

## 改代码时要知道的约束

- 所有界面文案集中在 `hakimi.cpp` 的 `TEXTS` 表 键是 `menu.title` 这类固定名字 加一句文案给七种语言各加一行即可 取值走 `text(语言, 键)` 找不到键会回落到中文
- 语言编号与显示名只在 `LANGUAGES` 里写一次 打印菜单和查表共用避免两处不同步
- 退出码固定 0 早先版本返回 `114514` 在 POSIX 上会被截成 82 看起来像崩溃
- 标准输入到 EOF 直接退出或返回菜单 不要用 `cin.clear()` 后继续 `getline` 那样会空转
- 加法用 `long long` 计算 防止接近 `INT_MAX` 的输入溢出

## 测试

```bash
g++ -std=c++17 -Wall -Wextra -o hakimi hakimi.cpp
bash tests/smoke.sh ./hakimi
```

冒烟用例用管道喂固定输入 不依赖交互终端

## 许可

MIT 见 [LICENSE](LICENSE)

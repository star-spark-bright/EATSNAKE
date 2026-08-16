# EATSnake

一个使用 C++ 与 Qt Widgets 编写的桌面贪吃蛇小游戏。游戏由定时器驱动，支持方向键控制、暂停、重新开始、实时计分，以及撞墙或撞到自身后的结束提示。

## 技术栈

- C++17
- Qt 5 或 Qt 6 Widgets
- CMake 3.16+

## 架构设计

- `SnakeGame`：游戏领域逻辑，维护蛇、食物、分数、方向与碰撞检测，并用 `QTimer` 自动推进游戏。
- `GameBoard`：仅负责绘制棋盘和转发键盘方向键输入。
- `MainWindow`：组装窗口、侧边栏、按钮和得分显示，协调 UI 与游戏逻辑。

所有界面均以 C++ 代码构建，未使用 `.ui` 或 QML 文件。源文件遵循声明/实现分离，位于 `src` 目录。

## 目录

```text
EATSNAKE/
├── CMakeLists.txt
├── readme.md
├── src/                 # 源代码
└── bin/                 # 可执行文件、PDB 等构建产物
```

## 构建和运行

请先安装 Qt（包含 Widgets 模块）和 CMake，并使 CMake 能找到 Qt。以下命令在 `EATSNAKE` 目录执行：

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvcxxxx_64"
cmake --build build --config Debug
.\bin\EATSnake.exe
```

将 `CMAKE_PREFIX_PATH` 替换为本机 Qt 安装目录；使用 MinGW 时也应选择与 Qt 套件匹配的编译器。生成的 `.exe`、`.pdb` 等运行时产物会写入 `bin`。

如果运行时提示缺少 Qt DLL，可在 Qt 命令行环境中执行：

```powershell
windeployqt .\bin\EATSnake.exe
```

## 操作说明

- 使用键盘 `↑`、`↓`、`←`、`→` 控制蛇移动方向。
- 吃到红色食物得 10 分并增长一格。
- 点击“暂停/继续”切换游戏状态，点击“重新开始”开始新游戏。
- 撞到边界或自身时游戏结束，并弹出最终得分。

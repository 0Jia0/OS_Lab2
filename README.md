# 内核printf与清屏功能实现
一个基于 RISC-V 架构的最小化操作系统实现，演示了基本的启动过程、UART 通信、格式化输出和清屏及控制台功能。

## 项目结构
```
lab2/
├── include/         # 头文件目录
│   ├── types.h      # 基本数据类型定义
│   ├── uart.h       # UART 驱动接口
│   ├── defs.h       # 内核函数声明
│   ├── param.h      # 系统参数定义
│   ├── memlayout.h  # 内存布局定义
│   ├── riscv.h      # RISC-V 架构定义
│   ├── spinlock.h   # 自旋锁定义
│   ├── sleeplock.h  # 睡眠锁定义
│   ├── fs.h         # 文件系统定义
│   ├── file.h       # 文件定义
│   └── proc.h       # 进程定义
│   └── console.h    # 控制台接口声明
│   └── inode.h      # inode 结构定义
│   └── kernel.h     # 内核全局声明
│   └── pipe.h       # 管道相关定义
│   └── printf.h     # printf 接口声明     
├── kernel/          # 内核源代码
│   ├── entry.S      # 汇编引导入口点
│   ├── kernel.ld    # 定义内存布局的链接脚本
│   ├── start.c      # 主内核 C 函数
│   ├── uart.c       # UART 驱动实现
│   ├── printf.c     # 格式化输出实现
│   ├── console.c    # 控制台抽象层
│   └── spinlock.c   # 自旋锁实现
│   └── simplified.c # 演示用简化代码 
├── Makefile         # 构建配置
└── README.md        # 本文档
└── report.md        # 实验报告
```

## 功能特性

1. **启动过程**: 完整的 RISC-V 启动序列，从汇编到 C 语言
2. **内存管理**: 正确的内存布局与 BSS 段初始化
3. **串行通信**: 用于控制台输出的 UART 驱动
4. **格式化输出**: 完整的 printf 实现，支持 %d、%x、%s、%c、%% 等格式
5. **控制台功能**: 支持清屏、退格等控制台操作，以及光标定位 (goto_xy)、颜色输出 (printf_color)、清除行 (clear_line)等高级控制台特性
6. **分层架构**: 清晰的硬件抽象层设计
7.  **跨平台**: 可在 QEMU RISC-V 虚拟机上运行

## 环境要求

### 必要工具

1. **RISC-V GNU 工具链**
```bash
   # Ubuntu/Debian
   sudo apt install gcc-riscv64-unknown-elf
   
   # 或从源码构建
   git clone https://github.com/riscv/riscv-gnu-toolchain
   cd riscv-gnu-toolchain
   ./configure --prefix=/opt/riscv --with-arch=rv64gc --with-abi=lp64d
   make
```

2. **QEMU RISC-V 模拟器**
```bash
   # Ubuntu/Debian
   sudo apt install qemu-system-riscv64
   
   # macOS
   brew install qemu
```

3. **构建工具**
```bash
   sudo apt install build-essential
```

## 构建方法

### 编译操作系统
```bash
make clean          # 清理之前的构建
make                # 构建 kernel.elf
```

### 构建目标
- `make` or `make all` - 构建内核
- `make clean` - 删除生成的文件
- `make disasm` - 生成反汇编用于调试
- `make qemu` - 构建并在 QEMU 中运行

## 运行方法

### 方法 1: 直接使用 QEMU 执行
```bash
make qemu
```

### 方法 2: 手动 QEMU 命令
```bash
qemu-system-riscv64 \
    -machine virt \
    -bios none \
    -kernel kernel.elf \
    -nographic
```

### 预期输出
```
=== 基本printf功能测试 ===
测试整数: 42
测试负数: -123
测试零: 0
测试十六进制: 0xabc
测试字符串: Hello
测试字符: X
测试百分号: %
INT_MAX: 2147483647
INT_MIN: -2147483648
NULL字符串: (null)
空字符串: 
=== 基本测试完成 ===

=== 开始测试控制台扩展功能 ===

测试1：清屏功能
3秒后清屏...
屏幕已清空！

测试2：光标定位功能
当前行 - 即将跳转到第5行第10列...
光标已定位到(10,5)位置！
回到正常输出位置

测试3：清除行功能

行已清除！现在在这一行输出。

测试4：颜色输出功能
这是红色文字
这是绿色文字
这是黄色文字
这是蓝色文字
这是洋红色文字
这是青色文字
这是白色文字
这是黑色文字（可能看不见）

=== 控制台扩展功能测试完成 ===

```

### 退出 QEMU
- 按 Ctrl+A，然后按 X 退出 QEMU
- 或使用 Ctrl+C 强制退出

## 调试方法

### GDB 调试
1. **终端 1** - 启动带 GDB 服务器的 QEMU:
```bash
   qemu-system-riscv64 -machine virt -bios none -kernel kernel.elf -nographic -s -S
```

2. **终端 2** - 连接 GDB:
```bash
   gdb-multiarch kernel.elf
   (gdb) target remote :1234
   (gdb) b _entry
   (gdb) c
   (gdb) layout asm
   (gdb) si
```

### 有用的 GDB 命令
- `si` - 单步执行一条汇编指令
- `ni` - 单步执行一条汇编指令（跳过函数调用）
- `info registers` - 显示寄存器值
- `x/10i $pc` - 显示下 10 条指令
- `x/10x $sp` - 显示栈内容

### 反汇编分析
```bash
make disasm
less kernel.disasm
```

## 架构细节

### 输出系统分层架构
```
printf() -> consputc() -> uartputc_sync() -> UART硬件寄存器
```

1. **printf层** (`kernel/printf.c`)
   - 格式化字符串解析
   - 支持 %d、%x、%s、%c、%% 等格式
   - 可变参数处理 (va_start, va_arg, va_end)
   - 线程安全 (使用自旋锁)
   - 颜色输出支持 (printf_color)
   - 格式化到缓冲区 (snprintf)

2. **console层** (`kernel/console.c`)
   - 控制台抽象
   - 特殊字符处理 (退格键、换行等)
   - 输入缓冲区管理
   - 清屏功能实现
   - 光标定位 (goto_xy)
   - 清除行功能 (clear_line)
   - ANSI转义序列处理

3. **uart层** (`kernel/uart.c`)
   - 硬件抽象层
   - UART寄存器直接操作
   - 同步/异步输出支持
   - 中断处理

### 启动序列
1. **硬件复位** - CPU 从 `_entry` 符号开始执行
2. **栈设置** - 初始化栈指针到 `_stack_top`
3. **BSS 清除** - 清零未初始化的全局变量
4. **C 入口** - 跳转到 `start()` 函数
5. **UART 初始化** - 配置串行通信
6. **printf 初始化** - 初始化格式化输出系统
7. **console 初始化** - 初始化控制台系统
8. **功能测试** - 测试各种输出格式和高级功能
9. **主循环** - 进入无限内核循环

### UART 配置
- **基地址**: 0x10000000 (QEMU virt 机器)
- **波特率**: 38400
- **数据格式**: 8 数据位, 1 停止位, 无校验
- **模式**: 轮询（无中断）

### 颜色系统
系统支持8种基本颜色：
- 黑色 (COLOR_BLACK = 0)
- 红色 (COLOR_RED = 1)
- 绿色 (COLOR_GREEN = 2)
- 黄色 (COLOR_YELLOW = 3)
- 蓝色 (COLOR_BLUE = 4)
- 洋红色 (COLOR_MAGENTA = 5)
- 青色 (COLOR_CYAN = 6)
- 白色 (COLOR_WHITE = 7)

## 故障排除

### 常见问题

1. **无输出**
   - 检查 QEMU 命令行参数
   - 验证 UART 基地址（virt 机器为 0x10000000）
   - 确保内核加载到正确地址（0x80000000）

2. **构建错误**
   - 验证 RISC-V 工具链安装
   - 检查 PATH 环境变量
   - 确保所有源文件都存在

3. **QEMU 无法启动**
   - 安装 qemu-system-riscv64 包
   - 检查 QEMU 版本兼容性
   - 验证 kernel.elf 文件是否存在

4. **颜色不显示**
   - 确保终端支持ANSI颜色
   - 检查QEMU配置是否正确
   - 验证颜色转义序列格式

### 调试输出
在汇编代码中添加调试字符:
```asm
li t0, 0x10000000    # UART base
li t1, 'D'           # Debug marker
sb t1, 0(t0)         # Output debug character
```

## 实现详情

### 核心功能实现

#### 1. 数字转换算法 (`printint`)
- **非递归实现**: 避免栈溢出，使用循环和字符数组
- **负数处理**: 先转换为正数，最后添加负号
- **边界情况**: 正确处理 INT_MIN (-2147483648)
- **多进制支持**: 十进制、十六进制转换

#### 2. 格式字符串解析 (`printf`)
- **状态机设计**: 普通字符直接输出，遇到%进入格式处理
- **多字符格式**: 支持 %ld、%llx 等长整型格式
- **错误处理**: 未知格式符输出原样
- **线程安全**: 使用自旋锁保护并发访问

#### 3. 清屏功能 (`clear_screen`)
- **ANSI转义序列**: 使用 `\033[2J\033[H` 清除屏幕并重置光标
- **跨平台兼容**: 在支持ANSI的终端中正常工作

#### 4. 控制台抽象层 (`console.c`)
- **特殊字符处理**: 退格键、换行、控制字符
- **输入缓冲区**: 128字节循环缓冲区
- **设备抽象**: 统一的读写接口
- **ANSI支持**: 完整的转义序列处理

#### 5. 光标定位 (goto_xy)
- **ANSI转义序列**: 使用 \033[y;xH 移动光标
- **坐标系统**: 支持行列坐标定位

#### 6. 颜色输出 (printf_color)
- **ANSI颜色序列**: 使用 \033[3Xm 设置前景色
- **颜色重置**: 输出后自动重置为默认颜色
- **格式兼容**: 支持所有标准格式符

#### 7. 清除行功能 (clear_line)
- **ANSI转义序列**: 使用 \033[2K 清除当前行
- **光标保持**: 清除后光标位置不变

### 测试用例

系统启动时会自动执行以下测试：

1. **基本格式化测试**
```c
   printf("测试整数: %d\n", 42);
   printf("测试十六进制: 0x%x\n", 0xABC);
```

2. **高级功能测试**
```c
   // 光标定位测试
   goto_xy(10, 5);
   printf("光标定位测试");

   // 颜色输出测试
   printf_color(COLOR_RED, "红色文字");
   printf_color(COLOR_GREEN, "绿色数字: %d", 123);

   // 清除行测试
   printf("这一行将被清除");
   clear_line();
```

### 设计优势

1. **分层抽象**: 每层职责清晰，便于维护和扩展
2. **线程安全**: 使用锁机制保护共享资源
3. **错误恢复**: 遇到错误时能够继续执行
4. **性能优化**: 非递归算法，避免栈溢出
5. **可扩展性**: 易于添加新的格式支持

## 开发说明

### 相对于 xv6 的简化
- 仅支持单核（无 SMP 支持）
- 无虚拟内存管理
- 无进程调度
- 无文件系统
- 仅基于轮询的 I/O
- 最小化错误处理
- 简化的锁实现（仅用于演示）

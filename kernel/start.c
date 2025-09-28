/**
 * RISC-V OS主入口点
 * 此文件包含汇编初始化后运行的C主函数
 */

#include "uart.h"
#include "kernel.h"
#include "printf.h"  // 添加 printf.h 包含
#include "console.h" // 添加 console.h 包含

void test_console_features(void) {
    printf("=== 开始测试控制台扩展功能 ===\n\n");
    
    // 测试1：清屏功能
    printf("测试1：清屏功能\n");
    printf("3秒后清屏...\n");
    
    // 简单延时循环（在实际系统中应该使用定时器）
    for (volatile int i = 0; i < 1000000; i++);
    
    clear_screen();
    printf("屏幕已清空！\n\n");
    
    // 测试2：光标定位
    printf("测试2：光标定位功能\n");
    printf("当前行 - 即将跳转到第5行第10列...\n");
    
    for (volatile int i = 0; i < 1000000; i++);
    goto_xy(10, 5);
    printf("光标已定位到(10,5)位置！\n");
    
    // 回到正常位置继续输出
    goto_xy(0, 8);
    printf("回到正常输出位置\n\n");
    
    // 测试3：清除行功能
    printf("测试3：清除行功能\n");
    
    for (volatile int i = 0; i < 1000000; i++);
    clear_line();
    goto_xy(0, 12);
    printf("行已清除！现在在这一行输出。\n\n");
    
    // 测试4：颜色输出功能
    printf("测试4：颜色输出功能\n");
    
    printf_color(COLOR_RED, "这是红色文字\n");
    printf_color(COLOR_GREEN, "这是绿色文字\n");
    printf_color(COLOR_YELLOW, "这是黄色文字\n");
    printf_color(COLOR_BLUE, "这是蓝色文字\n");
    printf_color(COLOR_MAGENTA, "这是洋红色文字\n");
    printf_color(COLOR_CYAN, "这是青色文字\n");
    printf_color(COLOR_WHITE, "这是白色文字\n");
    printf_color(COLOR_BLACK, "这是黑色文字（可能看不见）\n");

    printf("\n=== 控制台扩展功能测试完成 ===\n\n");
}

/**
 * 从汇编入口点调用的主内核函数
 * 执行硬件初始化并运行主内核循环
 */
void start() {
    // 初始化UART用于串行通信
    // 这允许我们输出文本到控制台进行调试和用户交互
    uart_init();
    
    // 初始化printf系统
    printfinit();
    
    // 初始化控制台系统
    consoleinit();
    
    // 基本printf功能测试
    printf("=== 基本printf功能测试 ===\n");
    printf("测试整数: %d\n", 42);
    printf("测试负数: %d\n", -123);
    printf("测试零: %d\n", 0);
    printf("测试十六进制: 0x%x\n", 0xABC);
    printf("测试字符串: %s\n","Hello");
    printf("测试字符: %c\n",'X');
    printf("测试百分号: %%\n");
    printf("INT_MAX: %d\n", 2147483647);
    printf("INT_MIN: %d\n", -2147483648);
    printf("NULL字符串: %s\n", (char*)0);
    printf("空字符串: %s\n","");
    printf("=== 基本测试完成 ===\n\n");
    
    // 测试扩展控制台功能
    test_console_features();
    
    // 主内核循环 - 保持系统运行
    // 在真正的操作系统中，这将是调度器或空闲循环
    // 对于我们的最小操作系统，我们只是防止系统退出
    while (1) {
        // 无限循环保持内核存活
        // 未来增强可以添加：
        // - 命令处理
        // - 任务调度  
        // - 中断处理
    }
}
/**
 * 本实验的简化实现
 * 包含各种内核函数的桩实现
 */

#include "kernel.h"

// 本实验的简化睡眠/唤醒
void sleep(void* chan, struct spinlock* lk) {
    // 简化实现：直接返回
    (void)chan;
    (void)lk;
}

void wakeup(void* chan) {
    // 简化实现：直接返回
    (void)chan;
}

// 简化进程函数
struct proc* myproc(void) {
    return 0; // 简化实现：返回空
}

int killed(struct proc* p) {
    (void)p;
    return 0; // 简化实现：从未被杀死
}

// 简化拷贝函数
int either_copyin(void* dst, int user_src, uint64 src, uint64 len) {
    (void)dst; (void)user_src; (void)src; (void)len;
    return 0; // 简化实现：总是成功
}

int either_copyout(int user_dst, uint64 dst, void* src, uint64 len) {
    (void)user_dst; (void)dst; (void)src; (void)len;
    return 0; // 简化实现：总是成功
}

// 简化中断函数
void push_off(void) {
    // 简化实现：什么都不做
}

void pop_off(void) {
    // 简化实现：什么都不做
}

// 全局CPU数组(简化)
struct cpu cpus[NCPU];
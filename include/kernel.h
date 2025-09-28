/**
 * Unified Kernel Header File
 * Contains all necessary definitions for the kernel
 */

#ifndef KERNEL_H
#define KERNEL_H

#include "types.h"
#include "param.h"
#include "defs.h"      // 包含 defs.h 来获取函数声明
#include "proc.h"      // 包含 proc.h 来获取结构体定义
#include "spinlock.h"  // 包含 spinlock 定义
#include "sleeplock.h" // 包含 sleeplock 定义
#include "file.h"      // 包含 file 定义
#include "inode.h"     // 包含 inode 定义
#include "pipe.h"      // 包含 pipe 定义

// 简化类型
typedef uint64 pagetable_t;

// 全局变量声明
extern struct cpu cpus[NCPU];
extern struct devsw devsw[NDEV];

// 常量
#define UART0 0x10000000L
#define CONSOLE 1

#endif /* KERNEL_H */

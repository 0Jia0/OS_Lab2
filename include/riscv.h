/**
 * RISC-V架构头文件
 * 包含RISC-V特定定义和寄存器访问宏
 */

#ifndef RISCV_H
#define RISCV_H

#include "types.h"

// RISC-V机器模式寄存器
#define MSTATUS_MIE (1L << 3)  // 机器模式中断使能
#define MIE_MTIE (1L << 7)     // 机器模式定时器中断使能
#define MIE_MEIE (1L << 11)    // 机器模式外部中断使能

// 内存映射I/O地址
#define UART0 0x10000000L      // UART0地址
#define VIRTIO0 0x10008000L    // VIRTIO设备地址
#define PLIC 0x0c000000L       // 中断控制器地址

// 寄存器访问辅助宏
#define w_mstatus(x) asm volatile("csrw mstatus, %0" : : "r" (x))  // 写mstatus寄存器
#define r_mstatus() ({ uint64 x; asm volatile("csrr %0, mstatus" : "=r" (x)); x; })  // 读mstatus寄存器

#define w_mie(x) asm volatile("csrw mie, %0" : : "r" (x))          // 写mie寄存器
#define r_mie() ({ uint64 x; asm volatile("csrr %0, mie" : "=r" (x)); x; })          // 读mie寄存器

#define w_mtvec(x) asm volatile("csrw mtvec, %0" : : "r" (x))      // 写mtvec寄存器
#define r_mtvec() ({ uint64 x; asm volatile("csrr %0, mtvec" : "=r" (x)); x; })      // 读mtvec寄存器

#define w_mepc(x) asm volatile("csrw mepc, %0" : : "r" (x))        // 写mepc寄存器
#define r_mepc() ({ uint64 x; asm volatile("csrr %0, mepc" : "=r" (x)); x; })        // 读mepc寄存器

#define w_mcause(x) asm volatile("csrw mcause, %0" : : "r" (x))    // 写mcause寄存器
#define r_mcause() ({ uint64 x; asm volatile("csrr %0, mcause" : "=r" (x)); x; })    // 读mcause寄存器

#define w_mtval(x) asm volatile("csrw mtval, %0" : : "r" (x))      // 写mtval寄存器
#define r_mtval() ({ uint64 x; asm volatile("csrr %0, mtval" : "=r" (x)); x; })      // 读mtval寄存器

#define w_mscratch(x) asm volatile("csrw mscratch, %0" : : "r" (x)) // 写mscratch寄存器
#define r_mscratch() ({ uint64 x; asm volatile("csrr %0, mscratch" : "=r" (x)); x; }) // 读mscratch寄存器

#endif /* RISCV_H */
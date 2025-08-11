#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  backtrace();
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// TODO 现在的 sigreturn 默认 return 0;
uint64
sys_sigreturn(void)
{
  struct proc *p = myproc();
  // 恢复原来的 trapframe;
  // 需要进行 memmove;
#if DEBUG
  printf("[DEBUG] p->trapframe->a0 : %p\n", p->trapframe->a0);
  printf("[DEBUG] p->ori_trapframe->a0 : %p\n", p->ori_trapframe->a0);
#endif
  memmove(p->trapframe, p->ori_trapframe, sizeof(struct trapframe));
  // printf("Test: the a0 is : %p\n", p->trapframe->a0);
  kfree((void*)p->ori_trapframe);
  p->ori_trapframe = 0;
  return p->trapframe->a0; // 返回 a0 的值;
}

uint64
sys_sigalarm(void)
{
  struct proc *p = myproc();

  // restore 2 个参数;
  int ticks;
  uint64 handler;

  argint(0, &ticks);
  argaddr(1, &handler);

  if (ticks < 0 || handler > MAXVA) {
    printf("sys_sigalarm: invalid ticks %d or handler %p\n", ticks, handler);
    exit(1);
  }

  // initialization;
  p->alarm_ticks = ticks;
  p->alarm_handler = handler;
  p->ticks_consumed = 0;
  return 0;
}
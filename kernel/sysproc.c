#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "sysinfo.h"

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

// trace system call
uint64
sys_trace(void)
{
  // get the fetch argument for the trace mask
  int mask;

  argint(0, &mask);
  return trace(mask);
}

uint64
sys_sysinfo(void)
{
  // 这里的目的是用来获取系统信息
  // 我们这个系统调用只希望填充 sysinfo 结构体
  uint64 addr;
  struct sysinfo si;
  argaddr(0, &addr);

  if (sysinfo(&si) < 0) {
    // 如果 sysinfo 返回错误，说明地址不合法
    return -1;
  }

  // 进行 copy
  if(copyout(myproc()->pagetable, addr, (char *)&si, sizeof(si)) < 0) {
    // 如果 copyout 失败，说明用户空间地址不合法
    return -1;
  }

  return 0;
}
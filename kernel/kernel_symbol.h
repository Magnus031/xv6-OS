// 这个是一个示例结构，用于存储地址和函数名
#include "types.h"

struct symbol {
    uint64 address;
    const char *name;
};

extern int num_symbols;
extern struct symbol kernel_symbols[];


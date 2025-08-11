# 这个python 文件的作用就是用来分析 kernel.sym 文件
# 并且用来生成 kernel/kernel_symbol.h 和 kernel/kernel_symbol.c 文件，方便后续的调用
import os

KERNEL_HEADER_FILE = 'kernel/kernel_symbol.h'
KERNEL_SOURCE_FILE = 'kernel/kernel_symbol.c'
SYMBOLE_FILE = './kernel.txt'

class SymbolGenerator:
    
    def __init__(self, sym_file):
        # sym_file 指的是 sym 文件的路径
        self.sym_file = sym_file
    
    def generate_header(self, header_file : str):
        # 这个函数的目的是用来生成 header 文件
        with open (header_file, 'w') as file:
            text = "// 这个是一个示例结构，用于存储地址和函数名\n"
            text += "#include \"types.h\"\n\n"
            text += "struct symbol {\n"
            text += "    uint64 address;\n"
            text += "    const char *name;\n"
            text += "};\n\n"
            text += "extern int num_symbols;\n"
            text += "extern struct symbol kernel_symbols[];\n\n"
            file.write(text)
        
    def generate_source(self, source_file : str):
        text = "// 这个是一个示例源文件，用于实现一些函数\n"
        text += "#include \"kernel_symbol.h\"\n\n"
        # 我们先需要解析 sym_file 文件，获取其中的符号信息
        kernel_symbol_map : dict = {str, str} 
        kernel_symbol_map = {}
        
        with open(self.sym_file, 'r') as file:
            count = 0
            for line in file:
                # 每一行都是 地址 类型 符号名
                parts = line.strip().split()
                if parts[2] == 'xrv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_zicsr2p0_zifencei':
                    continue
                if len(parts) != 3:
                    raise Exception("[DEBUG]Error, your symbol file has run across something bad\n")
                kernel_symbol_map[parts[0]] = parts[2]
                count += 1
        text += "struct symbol kernel_symbols[] = {\n"
        sorted_kernel_symbol_map = sorted(kernel_symbol_map.keys(), key=lambda x: int(x, 16))  # Sort by address
        for el in sorted_kernel_symbol_map:
            text += f"    {{0x{el}, \"{kernel_symbol_map[el]}\"}},\n"
        text += "};\n\n"
        text += "int num_symbols = sizeof(kernel_symbols) / sizeof(kernel_symbols[0]);\n"
        
        with open(source_file, 'w') as file:
            file.write(text)
            print(f"[DEBUG] {count} symbols have been parsed and written to {source_file}")

def main():
    symbolGenerator = SymbolGenerator(SYMBOLE_FILE)
    print(f"[DEBUG] Now we start to generate the {KERNEL_HEADER_FILE}")
    symbolGenerator.generate_header(KERNEL_HEADER_FILE)
    print(f"[DEBUG] Now we start to generate the {KERNEL_SOURCE_FILE}")
    symbolGenerator.generate_source(KERNEL_SOURCE_FILE)
    print(f"[DEBUG] All files have been generated successfully.")
    
    # 我现在要打印 KERNEL_HEADER_FILE 和 KERNEL_SOURCE_FILE 中生成的代码:
    with open(KERNEL_HEADER_FILE, 'r') as header_file:
        print(header_file.read())
    
    with open(KERNEL_SOURCE_FILE, 'r') as source_file:
        print(source_file.read())
    

if __name__ == "__main__":
    main()
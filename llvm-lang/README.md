# LLVM Language

- <https://llvm.org/docs/GettingStartedVS.html>
- <https://www.youtube.com/playlist?list=PLUDlas_Zy_qC7c5tCgTMYq2idyyT241qs>
- <https://www.nasm.us/docs/3.02/nasm03.html>

## How to Build

```bash
cmake -S llvm\llvm -B build -DLLVM_ENABLE_PROJECTS=clang -DLLVM_TARGETS_TO_BUILD=X86 -Thost=x64 -DLLVM_INCLUDE_TESTS=OFF -DLLVM_INCLUDE_EXAMPLES=OFF

# Clang compile
cls&&clang++ -g -O3 -std=c++20 abyss.cpp -o abyss.exe&&abyss.exe

# NASM
nasm -f win64 code.asm -o code.obj
clang code.obj -o code.exe
echo %ERRORLEVEL%
```

## Abyss Syntax

```abyss
main fn (){}
get_name fn () -> t {}

// c = char
// s = short
// i = integer
// f = float
// d = double
// w = word
// t = string (pointer to a stack address and string data saved in heap)

number: i = 1;
pointer: i = 0x7fffffffe9cc;

if number % 2 == 0
    {
    }
else
    {
    }
```

## ToDo

0. 🛠️ Bikin parsing token ke tree representation
    a. Pahami dulu apa yg termasuk expression apa yg termasuk statement
1. Use LLVM as Abstract Syntax Tree (AST) generator
2. Create our own Tree Parser like in the YouTube videos
3. Generate assembly x64 (NASM) syntax and run it
4. Refactor to use Peek() and Consume() methods 🛠️

# LLVM Language

- <https://llvm.org/docs/GettingStartedVS.html>

```bash
cmake -S llvm\llvm -B build -DLLVM_ENABLE_PROJECTS=clang -DLLVM_TARGETS_TO_BUILD=X86 -Thost=x64 -DLLVM_INCLUDE_TESTS=OFF -DLLVM_INCLUDE_EXAMPLES=OFF

cls&&clang++ -g -O3 -std=c++17 main.cpp&&a.ex
```

```draw_lang
main :: fn (){}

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

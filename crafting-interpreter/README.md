# Crafting Interpreters

- Easy to understand <https://craftinginterpreters.com/the-lox-language.html>
- Dragon Book <https://repository.unikom.ac.id/48769/1/Compilers%20-%20Principles,%20Techniques,%20and%20Tools%20(2006).pdf>

## Usage

```cargo
cargo run
```

## Knowledge Gain

1. **Compiler**: developer yg mengkompilasi, executable dibagikan ke pengguna dan pengguna yg menjalankan. Lebih cepat di sisi runtime karena setelah perubahan kode, executable dibikin ulang dan pengguna _hanya tinggal_ menjalankan saja. "We mean it translates source code to some other form but doesn’t execute it".
2. **Interpreter**: developer yg mbikin kode, kode + Virtual Machine dibagikan ke pengguna dan pengguna yg melakukan kompilasi dan menjalankan program. Ketika ada perubahan kode, pengguna perlu _mengkompilasi_ dan _menjalankan_ program ulang, jadi terlihat menjalankan dua hal. "we mean it takes in source code and executes it immediately".
3. **Parsing**: Token into Tree representation. Why? Because with just token, we don't have correlation and relation between one token and another, it just a bunch of token in a bucket.
4. **Static Analysis**: The meaning of Token & Tree. We have variable `X` as a tree node, but we don't know yet where it is declared, what type it is, what is current value. So static analysis do all of that.
5. **JIT**: it is an interpreter but we compile it into bytecode and then run it.
6. **Expression**: kumpulan data types & literals yg bermakna dan menghasilkan _value_. Menghasilkan sesuatu yg baru.
7. **Statement**: menghasilkan _effect_. Mengubah nilai sesuatu yg udah ada.

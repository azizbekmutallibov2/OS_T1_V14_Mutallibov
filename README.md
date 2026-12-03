# OS_T1_V14_Mutallibov

1-topshiriq, 14-variant. Bajardi: Mutallibov Azizbek (312-24).

## A qism: Hello World ning 4 bosqichli kompilyatsiyasi

```bash
gcc -E hello.c -o hello.i   # preprotsessor
gcc -S hello.i -o hello.s   # assembler kodi
gcc -c hello.s -o hello.o   # obyekt fayl
gcc hello.o -o hello        # linking
./hello
```

## B qism: ikkilik qidiruv (1-masala) va `int *qidir()` (2-masala)

```bash
gcc -Wall -Wextra main.c -o main
./main
```

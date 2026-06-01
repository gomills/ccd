# ccd - xxd rewrite

Rewriting the xxd binary with my own personal preferences of format. Just for learning C nothing fancy.

```text
~/ $ cat loremipsum.txt | ./ccd -c=9
00000000 (0000) | 4c6f 7265 6d20 6970 7375 6d20 646f 6c6f 7220 | Lorem ipsum dolor 
00000012 (0018) | 7369 7420 616d 6574 2c20 636f 6e73 6563 7465 | sit amet, consecte
00000024 (0036) | 7475 7220 6164 6970 6973 6369 6e67 2065 6c69 | tur adipiscing eli
00000036 (0054) | 742e 2050 7261 6573 656e 7420 7574 2072 7574 | t. Praesent ut rut
00000048 (0072) | 7275 6d20 656e 696d 2e20 5072 6f69 6e20 6469 | rum enim. Proin di
0000005a (0090) | 6374 756d 206e 6973 6c20 6672 696e 6769 6c6c | ctum nisl fringill
0000006c (0108) | 6120 7268 6f6e 6375 7320 6567 6573 7461 732e | a rhoncus egestas.
0000007e (0126) | 2049 6e74 6572 6475 6d20 6574 206d 616c 6573 |  Interdum et males
00000090 (0144) | 7561 6461 2066 616d 6573 2061 6320 616e 7465 | uada fames ac ante
000000a2 (0162) | 2069 7073 756d 2070 7269 6d69 7320 696e 2066 |  ipsum primis in f
000000b4 (0180) | 6175 6369 6275 732e 2053 6564 2075 6c74 7269 | aucibus. Sed ultri
000000c6 (0198) | 6365 7320 6573 7420 7574 2064 6961 6d20 6d61 | ces est ut diam ma
000000d8 (0216) | 7869 6d75 7320 756c 6c61 6d63 6f72 7065 722e | ximus ullamcorper.
000000ea (0234) | 2055 7420 6964 2073 6f6c 6c69 6369 7475 6469 |  Ut id sollicitudi
```

```text
~/ $ ./ccd -h
ccd usage:
        -h: print help
        -c: number of columns

Example: cat loremipsum.txt | ./ccd
```

## Building from source

```bash
gcc *.c -o ccd
```
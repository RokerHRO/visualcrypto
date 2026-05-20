# Visual Cryptography

See https://en.wikipedia.org/wiki/Visual_cryptography to get the idea.

## Compiling:
On Debian GNU/Linux you need  `libnetpbm-dev` (and a C++ compiler, of course):
```
c++ -Wall -O3 -o visualcrypto visualcrypto.cc -lnetpbm
```

## Example run
Consider this image:
 ![Original image](doc/example-code.png)

My program only can read PGM files. Therefore you run
```
visualcrypto -z 4444 -i example-code.pgm
```
and got 2 images: left_example-code.pgm and right_example_code.pgm:

 ![Left image](doc/left_example-code.png)

 ![Right image](doc/right_example-code.png)

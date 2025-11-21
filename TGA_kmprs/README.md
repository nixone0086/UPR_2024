# TGA Kompresor

Chervinskyi Nikita (CHE0086)

Jedná se o finální projekt pro kurz 'UPR' na VSB-TUO.

## Struktura projektu:
Všechen kód je obsažen v jednom souboru (main.c)

```
tga_compressor/
    main.c
    README.md
```

---

## Kompilace programu ⚙️

Pro zkompilování programu spusťte následující příkaz v bash:
```bash
gcc -o compressor main.c
```
'compressor' je název zkompilovaného programu, takže jej můžete nahradit libovolným jiným názvem.

Příklad s názvem 'out':

```bash
gcc -o out main.c
```

---

## Použití programu 🛠️

### Komprese:

Pro kompresi obrázku spusťte následující příkaz:

```bash
./compressor compress --input <input.tga> --output <output.jbk> --block-size <velikost> --max-diff <diff>
```

Tímto způsobem získáte zkomprimovaný obrázek ve formátu `JBK`.

Příklad:

```bash
/compressor compress --input img.tga --output img_compressed.jbk --block-size 64 --max-diff 70
```

### Dekomprese:

Pro dekompresi obrázku spusťte následující příkaz:

```bash
./compressor decompress --input <input.jbk> --output img_compressed
```

Tímto způsobem získáte dekomprimovaný obrázek z `JBK` souboru.

Příklad:

```bash
./compressor decompress --input img_compressed.jbk --output img_compressed
```

---

## Šťastnou kompresi! 😁




# TGA Compressor

Chervinskyi Nikita (CHE0086)

This is the final project for VSB-TUO 'UPR' course.

## Project structure:
All code is contained in one file (main.c)

```
tga_compressor/
    main.c
    README.md
```

---

## Program compilation ⚙️

To compile the program run the following command in a bash:
```bash
gcc -o compressor main.c
```
The 'commpressor' represents the name of compiled program, so you can replace It with any other name.

Example with 'out':

```bash
gcc -o out main.c
```

---

## Program usage 🛠️

### Compression:

To compress an image, run the following command:

```bash
./compressor compress --input <input.tga> --output <output.jbk> --block-size <velikost> --max-diff <diff>
```

It will give you the compressed image in `JBK` format.

Example:

```bash
/compressor compress --input img.tga --output img_compressed.jbk --block-size 64 --max-diff 70
```

### Decompression:

To decompress an image, run the following command:

```bash
./compressor decompress --input <input.jbk> --output img_compressed
```

It will give you the decompressed image from the `JBK` file.

Example:

```bash
./compressor decompress --input img_compressed.jbk --output img_compressed
```

---

## Happy compressing! 😁
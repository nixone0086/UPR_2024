#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct{
    uint8_t r,g,b; //unsigned int pro 8 bit 
}Pixel;

void pouziti(){
    printf("Použití:\n");
    printf("  Komprese: ./main compress --input <vstup.tga> --output <vystup.jbk> --block-size <velikost> --max-diff <diff>\n");
    printf("  Dekompres: ./main decompress --input <vstup.jbk> --output <vystup.tga>\n");
    exit(1);
}

int max_diff(Pixel a, Pixel b){
    return abs(a.r-b.r) +abs(a.g-b.g) +abs(a.b-b.b);
}

//kompress + prevod do jbk
void compress(const char *vstupni_soubor, const char *vystupni_soubor, int velikost_bloku, int max_rozdil){
    FILE *vstup =fopen(vstupni_soubor, "rb");
    if(!vstup){
        fprintf(stderr,"Chyba: Nelze otevřít vstupní soubor %s\n", vstupni_soubor);
        exit(1);
    }
    FILE *vystup =fopen(vystupni_soubor,"wb");//novy soubor pro jbk 

    uint8_t hlava[18]; //velikost hlavy tga
    fread(hlava, 1,18,vstup);

    int sirka =hlava[12] | (hlava[13] <<8);
    int vyska =hlava[14] | (hlava[15] <<8);

    if(sirka %velikost_bloku!=0 ||vyska % velikost_bloku !=0){
        fclose(vstup);
        fclose(vystup);
        fprintf(stderr, "Chyba: Rozměry obrázku musí být násobky velikosti bloku.\n");
        exit(1);
    }
    fwrite(&sirka,sizeof(int), 1,vystup);
    fwrite(&vyska,sizeof(int), 1,vystup);
    fwrite(&velikost_bloku,sizeof(int), 1,vystup);
    fwrite(&max_rozdil, sizeof(int), 1,vystup);

    Pixel *pixely =malloc(sirka *vyska *sizeof(Pixel));
    fread(pixely,sizeof(Pixel), sirka * vyska, vstup);

    long orig_velikost =sirka *vyska *sizeof(Pixel);
    long compr_velikost =0;

    for(int by =0;by<vyska;by+=velikost_bloku){ //  blok vertikal
        for(int bx =0;bx<sirka;bx+=velikost_bloku){ // blok horizontal
            for(int y =0;y <velikost_bloku; ++y){ //pixel ve vrtkl bloku 
                for(int x =0;x<velikost_bloku; ++x){ //pixel ve hrzntl bloku 
                    int idx =(by +y) *sirka +(bx +x);
                    Pixel aktualni =pixely[idx];

                    int delka_behu =1; 
                    for(int i=1;i<velikost_bloku *velikost_bloku-x-y *velikost_bloku; ++i){ 
                        int dalsi_idx =idx+i;
                        if(max_diff(aktualni, pixely[dalsi_idx]) >max_rozdil){ // kontrola max rozdilu
                            break;
                        }
                        ++delka_behu; 
                    }

                    fwrite(&aktualni, sizeof(Pixel), 1,vystup);
                    fwrite(&delka_behu, sizeof(int), 1,vystup);
                    compr_velikost += sizeof(Pixel) +sizeof(int);
                    x +=delka_behu -1; // posun na dalsi pixel
                }
            }
        }
    }
    free(pixely);
    fclose(vstup);
    fclose(vystup);
    //statistika
    printf("Komprese dokončena\n Původní velikost: %ld bajtů\n Velikost po kompresi: %ld bajtů\n", orig_velikost, compr_velikost); 
}

//dekompress jbk to tga
void decompress(const char *vstupni_soubor, const char *vystupni_soubor){
    FILE *vstup =fopen(vstupni_soubor,"rb");
    if(!vstup){
        fprintf(stderr, "Chyba: Nelze otevřít vstupní soubor %s\n", vstupni_soubor);
        exit(1);
    }
    FILE *vystup =fopen(vystupni_soubor, "wb");//novy soubor pro tga 
    
    int sirka, vyska, velikost_bloku, max_rozdil;
    fread(&sirka,sizeof(int), 1,vstup);
    fread(&vyska,sizeof(int), 1,vstup);
    fread(&velikost_bloku,sizeof(int), 1,vstup);
    fread(&max_rozdil,sizeof(int), 1,vstup);

    uint8_t hlava[18] ={0};//nastaveni tga obrazku
    hlava[2] =2;  
    hlava[12] =sirka & 0xFF;
    hlava[13] =(sirka >> 8) & 0xFF;
    hlava[14] =vyska & 0xFF;
    hlava[15] =(vyska >> 8) & 0xFF;
    hlava[16] =24; 

    fwrite(hlava, 1,18,vystup);

    Pixel *pixely =malloc(sirka *vyska *sizeof(Pixel));
   
    for(int by =0;by<vyska;by+=velikost_bloku){ 
        for(int bx =0;bx <sirka; bx+=velikost_bloku){ 
            for(int y =0; y <velikost_bloku; ++y){ 
                for(int x =0;x <velikost_bloku; ++x){ 
                    Pixel aktualni;
                    int delka_behu;

                    fread(&aktualni,sizeof(Pixel), 1,vstup);
                    fread(&delka_behu,sizeof(int), 1,vstup);

                    for(int i =0; i <delka_behu; ++i){ // vyplneni pixelu podle delky behu
                        int idx =(by + y) *sirka +(bx +x+i);
                        pixely[idx] =aktualni;
                    }
                    x +=delka_behu -1; // posun na dalsí pixel
                }
            }
        }
    }
    for(int y=0;y< vyska/2; ++y){ // prevracení obrazku vertikalne
        for(int x =0; x<sirka; ++x){
            Pixel temp =pixely[y *sirka + x];
            pixely[y *sirka +x] =pixely[(vyska -1 -y) *sirka +x];
            pixely[(vyska -1-y) *sirka +x] =temp;
        }
    }
    fwrite(pixely, sizeof(Pixel), sirka * vyska, vystup);

    free(pixely);
    fclose(vstup);
    fclose(vystup);
    //statistika
    printf("Dekompresce dokončena.\n Původní velikost: %ld bajtů\n Velikost po dekompresi: %ld bajtů\n", sirka * vyska * sizeof(Pixel), sirka * vyska * sizeof(Pixel));
}

int main(int argc, char **argv){
    if(argc <2){
        pouziti();
    }
    if(strcmp(argv[1], "compress") ==0){
        char *vstup =NULL, *vystup =NULL;
        int velikost_bloku =0, max_rozdil =0;

        for(int i=2; i <argc; i++){
            if(strcmp(argv[i],"--input") ==0 && i+1<argc){
                vstup = argv[++i];
            }else if(strcmp(argv[i],"--output") ==0 && i+1<argc){
                vystup =argv[++i];
            }else if(strcmp(argv[i],"--block-size") ==0 && i+1<argc){
                velikost_bloku =atoi(argv[++i]);
            }else if(strcmp(argv[i],"--max-diff") ==0 && i+1<argc){
                max_rozdil =atoi(argv[++i]);
            }else{
                pouziti();
            }
        }
        if(!vstup || !vystup || velikost_bloku <=0 ||max_rozdil <0){
            fprintf(stderr, "Chyba: Chybějící nebo neplatné argumenty pro kompresi.\n");
            pouziti();
        }
        compress(vstup, vystup, velikost_bloku, max_rozdil);

    }else if(strcmp(argv[1],"decompress") ==0){
        char *vstup =NULL, *vystup =NULL;

        for(int i=2;i<argc;i++){
            if(strcmp(argv[i],"--input") ==0 && i+1<argc){
                vstup =argv[++i];
            }else if(strcmp(argv[i],"--output") ==0 && i+1<argc){
                vystup =argv[++i];
            }else{
                pouziti();
            }
        }
        decompress(vstup, vystup);
    }else{
        pouziti();
    }
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int prace_file(const char *text, const char *podretezec, int dop_parametr){
    if(dop_parametr){
        while(*text){
            const char *t=text;
            const char *p=podretezec;
            while(*t && *p && tolower((unsigned char)*t) ==tolower((unsigned char)*p)){
                t++;
                p++;
            }
            if(*p =='\0') return 1;
            text++;
        }
        return 0;
    }else{
        return strstr(text, podretezec) != NULL;
    }
}

int main(int argc, char **argv){
    char *vstup=NULL;
    char *podretezec =NULL;
    char *vystup =NULL;
    int ignor_parametr =0;
    int vystupny_parametr =0;

    if(argc <3){
        if(argc ==1){
            printf("Input path not provided\n");
            return 1;
        }else{
            printf("Needle not provided\n");
            return 1;
        }
    }
    for(int i=1;i<argc;i++){
        if(strcmp(argv[i], "-i") ==0){
            if(ignor_parametr){
                printf("Parameter -i provided multiple times\n");
                return 1;
            }
            ignor_parametr =1;
        }else if(strcmp(argv[i], "-o") ==0){
            if(vystupny_parametr){
                printf("Parameter -o provided multiple times\n");
                return 1;
            }if(i+1<argc && argv[i+1][0]!='-'){
                vystup =argv[i+1];
                vystupny_parametr =1;
                i++;
            }else{
                printf("Missing output path\n");
                return 1;
            }
        }else if(vstup ==NULL){
            vstup =argv[i];
        }else if(podretezec ==NULL){
            podretezec =argv[i];
        }else{
            printf("Too many parameters provided\n");
            return 1;
        }
    }if(vstup ==NULL){
        printf("Input path not provided\n");
        return 1;
    }if(podretezec == NULL){
        printf("Needle not provided\n");
        return 1;
    }

    FILE *vstupny_file =fopen(vstup,"r");
    if(!vstupny_file){
        return 1;
    }
    FILE *vystupny_file =NULL;
    if(vystup){
        vystupny_file =fopen(vystup,"w");
        if(!vystupny_file){
            fclose(vstupny_file);
            return 1;
        }
    }
    char radek[101];
    while(fgets(radek,sizeof(radek),vstupny_file)){
        int found =prace_file(radek, podretezec,ignor_parametr);
        if(found){
            if(vystupny_file){
                fprintf(vystupny_file,"%s",radek);
            }else{
                printf("%s", radek);
            }
        }
    }
    fclose(vstupny_file);
    if(vystupny_file){
        fclose(vystupny_file);
    }

    return 0;
}
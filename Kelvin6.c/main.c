#include <stdio.h>
#include <ctype.h>
#include <string.h>
void prevod(char x[],int posledni){
    int lowercase =0,uppercase =0,space =0;
    char slova[51] ="";
    char vysledek[102] ="";
    size_t i =0;
    while(isspace(x[i])){
        i++;
    }
    for(size_t j=0;j<strlen(x);j++){
        if(islower(x[j])){
            lowercase++;
        }else if(isupper(x[j])){
            uppercase++;
        }else if(isspace(x[j])){
            space++;
        }
    }
    int prvni_slovo =1;
    while(sscanf(x+i,"%s",slova) ==1){
        char spravne[51] ="";
        int je_up =0;
        size_t len =strlen(slova);
        for(size_t j=0;j<len;j++){
            if(isupper(slova[j])){
                je_up =1;
                break;
            }
        }
        if(je_up){
            spravne[0] =(char)toupper(slova[0]);
            for(size_t j=1;j<len;j++){
                spravne[j] =(char)tolower(slova[j]);
            }
        }else{
            for(size_t j=0;j<len;j++){
                spravne[j] =(char)toupper(slova[j]);
            }
        }
        spravne[len] ='\0';
        int point =1;
        for(size_t j=1;j<len;j++){
            if(spravne[j] !=spravne[j-1]){
                spravne[point++] =spravne[j];
            }
        }
        spravne[point] ='\0';
        if(strlen(spravne)>0){
            if(!prvni_slovo){
                strcat(vysledek," ");
            }
            strcat(vysledek, spravne);
            prvni_slovo = 0;
        }
        i +=strlen(slova);
        while(isspace(x[i])){
            i++;
        }
    }
    int lowercase1 =0,uppercase1 =0,space1 =0;
    for(size_t j=0;j<strlen(vysledek);j++){
        if(islower(vysledek[j])){
            lowercase1++;
        }else if(isupper(vysledek[j])){
            uppercase1++;
        }else if(isspace(vysledek[j])){
            space1++;
        }
    }
    printf("%s\n", vysledek);
    printf("lowercase: %d -> %d\nuppercase: %d -> %d\nspaces: %d -> %d\n",
           lowercase, lowercase1, uppercase, uppercase1, space, space1);

    if(!posledni){
        printf("\n");
    }
}
int main(){
    int radky =0;
    scanf("%d",&radky);
    getchar();
    char x[200][51];
    for(int i=0;i<radky;i++){
        fgets(x[i], sizeof(x[i]),stdin);
        x[i][strcspn(x[i], "\n")] ='\0';
    }
    for(int i=0;i<radky;i++){
        prevod(x[i], i ==radky-1);
    }
    return 0;
}
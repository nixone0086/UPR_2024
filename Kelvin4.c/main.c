#include <stdio.h>
void horizont(int *zacatek, int *arr, int invalid){
    for (int i =0;i <9;i++){
        if(*zacatek>=9992)
            printf("%5d", *(zacatek)+i);
        if(*zacatek>=92 && *zacatek<9992)
            printf("%3d", *(zacatek)+i);
        if(*zacatek<92)
            printf("%d", *(zacatek)+i);
         if(*(arr +i)>0){ 
            printf(" ");
            for(int j =0; j <*(arr +i);j++){
                printf("#");
            }
        }
        printf("\n");
    }
    if(invalid >0){
        printf("invalid: ");
        for(int j =0;j <invalid;j++){
            printf("#");
        }
        printf("\n");
    }
}
void vertikal(int *zacatek, int *arr, int invalid, int pocetcisel){
    int maxpocet =0;
    for(int i = 0; i < 9; i++){
        if(*(arr + i) > maxpocet) 
            maxpocet = *(arr + i);
    }
    if(pocetcisel==0){
        printf("i");
        for(int i =0;i <9;i++){
            printf("%d",*(zacatek) +i);
        }
        printf("\n");
    }else{
    for(int i=maxpocet +1;i >0;i--){ 
        if(invalid >0&& i<=invalid) 
            printf("#"); 
        else 
            printf(" "); 
        for(int j =0;j <9;j++){
            if(*(arr +j)>=i) 
                printf("#");
            else 
                printf(" "); 
        }
        printf("\n");
    }
    printf("i");
    for(int i =0;i <9;i++){
        printf("%d",*(zacatek) +i);
    }
   printf("\n");
    }
}
int main(){
    int arr[9]={}; 
    char ch;
    scanf("%c",&ch); 
    if(ch!='v'&& ch !='h'){
        printf("Neplatny mod vykresleni\n");
        return 1;
    }
    int pocetcisel =0,zacatek=0,invalid=0,hodnota =0;
    scanf("%d %d", &pocetcisel, &zacatek);
    for(int i =0; i <pocetcisel;i++){
        scanf("%d", &hodnota);
        if(hodnota >= zacatek && hodnota < zacatek +9)
            (*(arr +(hodnota -zacatek)))++;
        else
            invalid++;
    }
    if(ch =='h')
        horizont(&zacatek, arr, invalid);
    else
        vertikal(&zacatek, arr, invalid,pocetcisel);
    return 0;
}
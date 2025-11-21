#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int index;
    char nazev[100];  
    float zacatek_dnu;
    float konec_dnu;
    int pocet_obchodu;
}Zaznam;

void volumee(int cislo, char* nove_cislo){
    char arr[50];
    sprintf(arr, "%d",cislo);
    size_t len =strlen(arr);
    int misto =0;
    int pocet =0;
    for(int i=len-1;i>=0;i--){
        if(pocet ==3){
            nove_cislo[misto++] ='_';  
            pocet =0;
        }
        nove_cislo[misto++] =arr[i];
        pocet++;
    }
    int start =0;
    int end =misto-1;
    while(start<end){
        char x =nove_cislo[start];
        nove_cislo[start] =nove_cislo[end];
        nove_cislo[end] =x;
        start++;
        end--;
    }
    nove_cislo[misto] ='\0';
}
int main(int argc, char **argv){
    if(argc!=3){
        printf("Wrong parameters\n");
        return 1;
    }
    char *ticker =argv[1];  
    int a =atoi(argv[2]);
    if(a<=0){
        printf("Wrong parameters\n");
        return 1;
    }
    Zaznam zaznamy[200];
    int found =0; 
    int ceny2 =-1;
    int max_volume =0;
    for(int i =0;i<a;i++){
        char line[200];
        fgets(line, sizeof(line), stdin);
        sscanf(line, "%d,%99[^,],%f,%f,%d", 
               &zaznamy[i].index, 
               zaznamy[i].nazev, 
               &zaznamy[i].zacatek_dnu, 
               &zaznamy[i].konec_dnu, 
               &zaznamy[i].pocet_obchodu);
        if(strcmp(zaznamy[i].nazev, ticker) ==0){
            found =1;  
            if(zaznamy[i].pocet_obchodu > max_volume){
                max_volume =zaznamy[i].pocet_obchodu;
                ceny2 =i;
            }
        }
    }
    if(!found){
        printf("<html>\n<body>\n<div>\nTicker %s was not found\n</div>\n", ticker);
    }else{
        printf("<html>\n<body>\n<div>\n<h1>%s: highest volume</h1>\n", ticker);
        
        char novy_volume[50];
        volumee(max_volume, novy_volume);
        printf("<div>Day: %d</div>\n", zaznamy[ceny2].index);
        printf("<div>Start price: %.2f</div>\n", zaznamy[ceny2].zacatek_dnu);
        printf("<div>End price: %.2f</div>\n", zaznamy[ceny2].konec_dnu);
        printf("<div>Volume: %s</div>\n", novy_volume);
        printf("</div>\n");
    }

    printf("<table>\n<thead>\n<tr><th>Day</th><th>Ticker</th><th>Start</th><th>End</th><th>Diff</th><th>Volume</th></tr>\n</thead>\n<tbody>\n");

    for(int i=a-1;i>=0;i--){
        char novy_volume[50];
       volumee(zaznamy[i].pocet_obchodu, novy_volume);
        if(strcmp(zaznamy[i].nazev,ticker) ==0){
            printf("<tr>\n\t<td><b>%d</b></td>\n\t<td><b>%s</b></td>\n\t<td><b>%.2f</b></td>\n\t<td><b>%.2f</b></td>\n\t<td><b>%.2f</b></td>\n\t<td><b>%s</b></td>\n</tr>\n", 
                    zaznamy[i].index, 
                    zaznamy[i].nazev, 
                    zaznamy[i].zacatek_dnu, 
                    zaznamy[i].konec_dnu, 
                    zaznamy[i].konec_dnu - zaznamy[i].zacatek_dnu, 
                    novy_volume);
        }else{
            printf("<tr>\n\t<td>%d</td>\n\t<td>%s</td>\n\t<td>%.2f</td>\n\t<td>%.2f</td>\n\t<td>%.2f</td>\n\t<td>%s</td>\n</tr>\n",  
                    zaznamy[i].index, 
                    zaznamy[i].nazev, 
                    zaznamy[i].zacatek_dnu, 
                    zaznamy[i].konec_dnu, 
                    zaznamy[i].konec_dnu - zaznamy[i].zacatek_dnu,
                    novy_volume);
        }
    }
    printf("</tbody>\n</table>\n</body>\n</html>\n");

    return 0;
}
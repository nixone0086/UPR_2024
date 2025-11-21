#include <stdio.h>
#include <stdlib.h>

void platno(int rows,int cols,char *polle){
    for(int i =0; i <rows;i++){
        for(int j=0;j <cols;j++){
            printf("%c",polle[i *cols +j]);
        }
        printf("\n");
    }
}
void pohyb_zelv(int zelva_row[],int zelva_col[],char smner_zelv[],int pocet_zelv,int rows,int cols){
    for(int i=0;i<pocet_zelv; i++){
        if(smner_zelv[i] =='r'){
            zelva_col[i] =(zelva_col[i] +1) %cols;
        }else if(smner_zelv[i] =='l'){
            zelva_col[i] =(zelva_col[i] -1+cols) %cols;
        }else if(smner_zelv[i] =='u'){
            zelva_row[i] =(zelva_row[i] -1+rows) %rows;
        }else if(smner_zelv[i] =='d'){
            zelva_row[i] =(zelva_row[i] +1) %rows;
        }
    }
}
void right(char smner_zelv[],int pocet_zelv){
    for(int i =0; i<pocet_zelv; i++){
        if(smner_zelv[i] =='r'){
            smner_zelv[i] ='d';
        }else if(smner_zelv[i] =='d'){
            smner_zelv[i] ='l';
        }else if(smner_zelv[i] =='l'){
            smner_zelv[i] ='u';
        }else if(smner_zelv[i]=='u'){
            smner_zelv[i] ='r';
        }
    }
}
void left(char smner_zelv[],int pocet_zelv){
    for(int i =0; i <pocet_zelv;i++){
        if(smner_zelv[i]=='r'){
            smner_zelv[i] ='u';
        }else if(smner_zelv[i] =='u'){
            smner_zelv[i] ='l';
        }else if(smner_zelv[i] =='l'){
            smner_zelv[i] ='d';
        }else if(smner_zelv[i]=='d'){
            smner_zelv[i] ='r';
        }
    }
}
void vykres(char *polle,int zelva_row[],int zelva_col[],int pocet_zelv,int cols){ 
    for(int i =0;i <pocet_zelv;i++){
        int napln =zelva_row[i]*cols +zelva_col[i];
        polle[napln] =(polle[napln] =='o')?'.':'o';
    }
}
int main(){
    int rows, cols;
    scanf("%d%d",&rows,&cols);
    int zelva_row[3];
    int zelva_col[3];
    char smner_zelv[3];
    int pocet_zelv=1;
    zelva_row[0]=0;
    zelva_col[0]=0;
    smner_zelv[0]='r';

    char *polle =(char *)malloc(rows *cols *sizeof(char));
    for(int i =0;i <rows;i++){ 
        for(int j =0;j <cols;j++){
            polle[i *cols +j] ='.'; 
        } 
    }
    char *smner =(char *)malloc(sizeof(char)*120);
    for(int i =0;i <120; i++){
        scanf(" %c",smner+i);
        if(*(smner +i) =='x')
            break;
        if(*(smner +i) =='m')
            pohyb_zelv(zelva_row, zelva_col, smner_zelv, pocet_zelv, rows, cols);
        if(*(smner +i) =='r')
            right(smner_zelv, pocet_zelv);
        if(*(smner +i) =='l')
            left(smner_zelv, pocet_zelv);
        if(*(smner +i) =='o')
            vykres(polle, zelva_row, zelva_col, pocet_zelv, cols);
        if(*(smner +i) =='f'){
            if(pocet_zelv <3){
                zelva_row[pocet_zelv] =0;
                zelva_col[pocet_zelv] =0;
                smner_zelv[pocet_zelv] ='r';
                pocet_zelv++;
            }
        }
    }
    platno(rows,cols,polle);
    free(polle);
    free(smner);
    return 0;
}
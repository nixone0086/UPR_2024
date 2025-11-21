#include <stdio.h>
int main() {
    int obrazec = 0;
    int a = 0;
    int b = 0;
    int vnitr =0; //for 2 & 9
    scanf("%d%d%d", &obrazec, &a, &b);
    if(obrazec<0 ||obrazec==8 || obrazec>9)
        printf("Neznamy obrazec\n");
    if(obrazec==0){
        for(int i =1;i<=b; i++){
            for(int j =1;j<a ;j++){
                printf("x");
            }
            printf("x\n");
        }
    }
    if(obrazec==1){
         for(int i =1;i<=b; i++){
            for(int j =1;j<a ;j++){
                (i>1 && i<b && j>1 && j<a)? printf(" "):printf("x");
            }
            printf("x\n");
        }  
    }
    if(obrazec==2){
        for(int i=1;i<=b;i++){
            printf("x"); 
            for (int j=1;j<a;j++){
                if(j==a-1) 
                    printf("x\n"); 
                else if(i==1 || i==b) 
                    printf("x"); 
                else{
                    printf("%d",vnitr); 
                    vnitr = (vnitr+1)%10; 
                }
            }
        }
    }
    if(obrazec==3){
        b=0;
        for(int i=0;i<a;i++){
            for(int j=0;j<i;j++){
                printf(" ");
            }
            printf("x\n");            
        }
    }
    if(obrazec==4){
        for (int i=0;i<a;i++){
            for (int j=0;j<a;j++){
                (j==a-1-i)?printf("x"):printf(" ");
            }
            printf("\n");
        }
    }
    if(obrazec==5){
        b = 0;
        if(a % 2 == 0)
            printf("Spatne cislo!\n");
        else{
            for(int i=1;i<=a;i++){
                for(int j=i;j<a;j++){
                    printf(" ");
                }
                printf("x");
                if(i>1){
                    for(int j=1;j<2*(i-1);j++){
                        (i==a)?printf("x"):printf(" ");
                    }
                    printf("x");
                }
                for(int j=0;j<(a -i);j++){
                    printf(" ");
                }
                printf("\n");
            }
        }
    }
    if(obrazec==6){
        if(a%2!=0){
            for(int i=1;i<=a;i++){
                printf("x");
            }
            printf("\n");
            for(int l =1;l<b;l++){
                for(int k =1;k<=a/2;k++){
                    printf(" ");
                }
                printf("x\n");
            }     
        }else
            printf("Spatne cislo!\n");
    }
    if(obrazec==7){
        if(b%2==0)
            printf("Spatne cislo!\n");
        else{
            for(int i=1;i<=b;i++){
                for(int j =1;j<a-1;j++){
                    if(j==1)
                        printf("x");
                    if(j>0 &&j<a && i!=b/2+1)
                        printf(" ");
                    if(i==b/2+1)
                        printf("x");      
                }  
                printf("x\n");
            }
        }
    }
    if(obrazec==9){
        for(int i =0; i<a; i++){
            printf("x");
        }
        printf("\n");
        for(int i =0; i< b-2;i++){
            printf("x");  
            for(int j =0; j<a-2;j++){
                printf("%d",(vnitr +j* (b -2))%10); 
            }
            vnitr++; 
            printf("x\n");   
        }
        for(int i =0;i <a;i++){
            printf("x");
        }
        printf("\n");
    }
    return 0;
}
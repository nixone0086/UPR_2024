#include <stdio.h>
int main(){
    int money;
    int b5000, b2000,b1000,b500,b200,b100;
    printf("Input number: ");
    scanf("%d", &money);
    if(money>=5000){
        b5000 = money/5000; 
        b2000 = (money-(b5000*5000))/2000;
        b1000 = (money-(b5000*5000+b2000*2000))/1000;
        b500  = (money-(b5000*5000+b2000*2000+b1000*1000))/500;
        b200  = (money-(b5000*5000+b2000*2000+b1000*1000+b500*500))/200;
        b100  = (money-(b5000*5000+b2000*2000+b1000*1000+b500*500+b200*200))/100;
    }
    else if(money >=2000 && money <5000){
        b5000 = 0;
        b2000 = money/2000;
        b1000 = (money-(b2000*2000))/1000;
        b500  = (money-(b2000*2000+b1000*1000))/500;
        b200  = (money-(b2000*2000+b1000*1000+b500*500))/200;
        b100  = (money-(b2000*2000+b1000*1000+b500*500+b200*200))/100;
    }
    else if(money >=1000 && money <2000){
        b5000 = 0;
        b2000 = 0;
        b1000 = money/1000;
        b500 = (money-(b1000*1000))/500;
        b200 = (money-(b1000*1000+b500*500))/200;
        b100 = (money-(b1000*1000+b500*500+b200*200))/100;
    }
    else if(money >=500 && money<1000){
        b5000 = 0;
        b2000 = 0;
        b1000 = 0;
        b500 = money/500;
        b200 = (money-(b500*500))/200;
        b100 = (money-(b500*500+b200*200))/100;
    }
    else if(money >=200 && money<500){
        b5000 = 0;
        b2000 = 0;
        b1000 = 0;
        b500 = 0;
        b200 = money/200;
        b100 = (money-(b200*200))/100;
    }
    else if(money>=100 && money<200){
        b5000 = 0;
        b2000 = 0;
        b1000 = 0;
        b500 = 0;
        b200 = 0;
        b100 = money/100;
    }else{
        b5000 = 0;
        b2000 = 0;
        b1000 = 0;
        b500 = 0;
        b200 = 0;
        b100 = 0;
    }
    printf("\nBankovka 5000: ""%d""x\n",b5000);
    printf("Bankovka 2000: ""%d""x\n",b2000);
    printf("Bankovka 1000: ""%d""x\n",b1000);
    printf("Bankovka 500: ""%d""x\n",b500);
    printf("Bankovka 200: ""%d""x\n",b200);
    printf("Bankovka 100: ""%d""x\n",b100);
    return 0;
}
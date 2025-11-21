#include "drawing.h"
void prerus_cara(int del){
    move_to(5, 26); 
    draw_pixel(); 
    for(int i =0;i<del;i++){
        set_blue_color();
        move_right();
        if(i %2!=0&&i!= 0)
            draw_pixel();
    }
    for(int i =0;i<del-1;i++){
        set_red_color();
        move_down();
        if(i%2 == 0)
            draw_pixel();
    }
    move_to(19, 26); 
    for(int i =0;i<del-1;i++){
        set_yellow_color();
        move_right();
        if(i%2==0)
            draw_pixel();
    }
    move_to(19, 41); 
    for(int i=0;i<del;i++){
        set_green_color();
        move_right();
        if(i%2==0)
            draw_pixel();
    }
    animate();
}
void schody(int pocet){
    move_to(2, 10); 
    draw_pixel(); 
    if(pocet>3){
        for(int i =0;i<10;i++){set_blue_color();move_right();draw_pixel();}
        for(int i =0;i<3;i++){set_green_color();move_down();draw_pixel();}
    pocet--;
    }
    if(pocet>2){
        for(int i =0;i<7;i++){set_red_color();move_right();draw_pixel();}
        for(int i =0;i<7;i++){set_white_color();move_down();draw_pixel();}
        pocet--;
    }
    if(pocet>1){
        for(int i =0;i<15;i++){set_yellow_color();move_right();draw_pixel();}
        for(int i =0;i<7;i++){set_black_color();move_down();draw_pixel();}
        pocet--;
    }
    if(pocet>0){
        for(int i =0;i<25;i++){set_black_color();move_right();draw_pixel();}
        for(int i =0;i<3;i++){set_green_color();move_down();draw_pixel();}
        pocet--;
    }
    animate();
}   
void kvetina(int x, int y){
    //lepiste
    move_to(x - 1,y +1); 
    for(int i =0;i<5;i++){set_yellow_color(); draw_pixel(); move_down();}
    move_to(x -0,y +0); 
    for(int i =0; i<3;i++){set_yellow_color(); draw_pixel(); move_down();}
    move_to(x+1,y + -1); 
    set_yellow_color(); draw_pixel(); move_down();
    move_to(x-2,y+2); 
    for(int i =0;i<9; i++){set_yellow_color(); draw_pixel(); move_right();}
    move_to(x -3,y+3); 
    for(int i =0;i <7; i++){set_yellow_color(); draw_pixel(); move_right();}
    move_to(x -1,y +11); 
    for(int i=0;i <5; i++){set_yellow_color(); draw_pixel(); move_down();}
    move_to(x-0,y +12); 
    for(int i =0;i<3;i++){set_yellow_color(); draw_pixel(); move_down();}
    move_to(x+1,y + 13); 
    set_yellow_color(); draw_pixel(); move_down();
    //stonek
    move_to(x +4,y +2); 
    for(int i =0;i<9;i++){set_yellow_color(); draw_pixel(); move_right();}
    move_to(x+5,y +3); 
    for(int i =0; i<7;i++){set_yellow_color(); draw_pixel(); move_right();}
    //vnitr
    for(int i =x-1;i<=x+3;i++){
        move_to(i, y+2);
        for(int j =0;j<9;j++){
            set_black_color();
            draw_pixel();
            move_right();
        }
    }
    //listi
    move_to(x +6,y+5); 
    for(int i =0; i<3; i++){set_green_color(); draw_pixel(); move_right();}
    move_to(x + 6,y + 6); 
    for(int i =0; i <13;i++){set_green_color(); draw_pixel(); move_down();}
    move_to(x +12,y + 7); 
    for(int i =0; i<3;i++){set_green_color(); draw_pixel(); move_right();}
    move_to(x + 11, y + 8); 
    for(int i =0;i<3;i++){set_green_color(); draw_pixel(); move_right();}
    move_to(x + 10, y + 5); 
    for(int i =0;i<3; i++){set_green_color(); draw_pixel(); move_left();}
    move_to(x + 9,y + 4); 
    for(int i = 0; i<3; i++){set_green_color(); draw_pixel(); move_left();}
    move_to(x + 15,y + 5); 
    for(int i = 0; i<3; i++){set_green_color(); draw_pixel(); move_left();}
    move_to(x + 14,y + 4); 
    for(int i=0;i<3;i++){set_green_color(); draw_pixel(); move_left();}
    animate();
}
void louka(int radky, int sloupce){
    move_to(1,1);
    for(int i=0; i<100;i++){
        for(int j=0; j<100;j++){set_blue_color(); draw_pixel(); move_right();}
        printf("\n");
    }
    int mzra_horiz = 12; 
    int mzra_vert = 25; 
    for(int i =0; i<radky; i++){
        for(int j =0;j<sloupce; j++){
            int x =j*mzra_horiz + 5;
            int y =i *mzra_vert +7; 
            kvetina(x, y); 
        }
    }
}
void cze(int x, int y){
    //modra
    move_to(x+1,y+1);
    for(int i =0; i<6;i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+1,y+2);
    for(int i =0; i<6;i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+2,y+3);
    for(int i =0; i<4;i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+2,y+4);
    for(int i =0; i<4;i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+3,y+5);
    for(int i =0; i<3;i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+3,y+6);
    for(int i =0; i<3;i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+4,y+7);
    for(int i = 0; i<1;i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+4,y+8);
    for(int i =0; i<1;i++){set_blue_color(); draw_pixel(); move_down();}
    //bila
    move_to(x+1,y+3);
    for(int i =0; i<20;i++){set_white_color(); draw_pixel(); move_right();}
    move_to(x+2,y+5);
    for(int i =0; i<18;i++){set_white_color(); draw_pixel(); move_right();}
    move_to(x+3,y+7);
    for(int i =0; i<16;i++){set_white_color(); draw_pixel(); move_right();}
    //cervena
    move_to(x+4,y+9);
    for(int i =0; i<14;i++){set_red_color(); draw_pixel(); move_right();}
    move_to(x+5,y+7);
    for(int i =0; i<16;i++){set_red_color(); draw_pixel(); move_right();}
    move_to(x+6,y+3);
    for(int i =0; i<20;i++){set_red_color(); draw_pixel(); move_right();}
}
void vsb(int x, int y){
    move_to(x+1,y+1);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+1,y+2);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}
    
    move_to(x+3,y+7);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+3,y+8);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}

    move_to(x+5,y+13);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+5,y+14);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}

    move_to(x+3,y+19);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+3,y+20);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}

    move_to(x+1,y+25);
    for(int i = 0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}
    move_to(x+1,y+26);
    for(int i =0; i<8; i++){set_blue_color(); draw_pixel(); move_down();}

    move_to(x+1000,y);
    for(int i =0; i<1; i++){set_black_color(); draw_pixel(); move_right();}
}
void animace(){
    for(int i =2;i<18;i++){
        for(int j =i;j<i +14; j++){
            printf("\x1b[2J");
            move_to(i, j); 
            cze(i, j);  
            move_to(i -2,j+30); 
            vsb(i -2,j+30);     
            animate_ms(70); 
        }
    }
}
int main(){
    // Keep this line here
    clear_screen();
    // Load the input - what should be drawn.
    int drawing = 0;
    scanf("%d", &drawing);
    // Put your drawing code here
    if(drawing==0)
        prerus_cara(15);
    if(drawing==1)
        schody(4);//1-4
    if(drawing==2)
        kvetina(5,35);//prvni >4  druhe >1
    if(drawing==3)
        louka(3,2);
    if(drawing==4)
        animace();
    // Keep this line here
    end_drawing();
    return 0;
}
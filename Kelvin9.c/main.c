#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct{
    unsigned char *data;
    int width;
    int height;
    int bit_pixels;
    int byte_string;
} TGAImage;

int main(int argc, char **argv){
    if(argc !=4){
        printf("Wrong parameters\n");
        return 1;
    }
    FILE *file =fopen(argv[1], "rb");
    if(!file){
        printf("Could not load image\n");
        return 1;
    }
    unsigned char header[18];
    fread(header,sizeof(unsigned char),18,file);

    TGAImage image;
    image.width =header[12] +header[13] *256;
    image.height =header[14] +header[15] *256;
    image.bit_pixels =header[16];
    image.byte_string =(image.width *image.bit_pixels)/8;
    image.data =(unsigned char *)malloc(image.height *image.byte_string);

    fseek(file,18,SEEK_SET);
    fread(image.data,sizeof(unsigned char),image.height *image.byte_string, file);
    fclose(file);

    TGAImage font[26];
    for(int i=0;i<26;i++){
        char font_file[100];
        snprintf(font_file,sizeof(font_file),"%s/%c.tga",argv[3], 'A'+i);
        FILE *File_font = fopen(font_file,"rb");

        unsigned char font_header[18];
        fread(font_header,sizeof(unsigned char),18,File_font);
        font[i].width =font_header[12] +font_header[13] *256;
        font[i].height =font_header[14] +font_header[15] *256;
        font[i].bit_pixels =font_header[16];
        font[i].byte_string =(font[i].width *font[i].bit_pixels)/8;
        font[i].data =(unsigned char *)malloc(font[i].height *font[i].byte_string);

        fseek(File_font, 18,SEEK_SET);
        fread(font[i].data,sizeof(unsigned char),font[i].height *font[i].byte_string,File_font);
        fclose(File_font);
    }
    int up =0, down =0;
    if(scanf("%d %d",&up,&down) != 2){
        printf("Wrong parameters\n");
        return 1;
    }
    char **text_on_foto=(char **)malloc((up +down) *sizeof(char *));
    getchar(); 
    for(int i=0;i<up+down;i++){
        text_on_foto[i] =(char *)malloc(100 *sizeof(char));
        fgets(text_on_foto[i],100,stdin);
        text_on_foto[i][strcspn(text_on_foto[i], "\n")] =0; 
    }
    int y =10;
    for(int i=0;i<up;i++){
        size_t length_line =strlen(text_on_foto[i]);
        int width_line =0;
        for(size_t j =0;j<length_line;j++){
            char c =toupper(text_on_foto[i][j]);
            if(c>='A'&&c<='Z')
                width_line +=font[c -'A'].width +2;
            else
                width_line +=2;
        }
        int x =(image.width -width_line)/2; 
        for(size_t j =0;j<length_line;j++){
            char c =toupper(text_on_foto[i][j]);
            if(c >='A'&&c<='Z'){
                TGAImage *letters =&font[c-'A'];
                for(int k=0;k<letters->height;k++){
                    for(int l=0;l<letters->width;l++){
                        unsigned char *pixel =&letters->data[(k*letters->byte_string) +(l*3)];
                        if(pixel[0]!= 0||pixel[1]!=0||pixel[2]!= 0){
                            unsigned char *pixel_point = &image.data[((y + k) * image.byte_string) + ((x + l) * 3)];
                            pixel_point[0] =pixel[0];
                            pixel_point[1] =pixel[1];
                            pixel_point[2] =pixel[2];
                        }
                    }
                }
                x +=font[c -'A'].width +2;
            }else if(c ==' '){
                x +=10;
            }
        }
        y +=34;
    }
    y =image.height -down*34-10;
    for(int i =up;i<up +down; i++){
        size_t length_line =strlen(text_on_foto[i]);
        int width_line =0;
        for(size_t j =0;j<length_line;j++){
            char c =toupper(text_on_foto[i][j]);
            if(c >='A'&&c<='Z'){
                width_line +=font[c -'A'].width +2;
            }else{
                width_line +=2;
            }
        }
        int x =(image.width -width_line)/2; 
        for(size_t j =0;j<length_line;j++){
            char c =toupper(text_on_foto[i][j]);
            if(c >= 'A'&&c<='Z'){
                TGAImage *letters =&font[c-'A'];
                for(int k=0;k<letters->height;k++){
                    for(int l=0;l<letters->width;l++){
                        unsigned char *pixel =&letters->data[(k *letters->byte_string)+(l*3)];
                        if(pixel[0]!=0||pixel[1]!=0||pixel[2]!=0){
                            unsigned char *pixel_point = &image.data[((y+k)*image.byte_string)+((x+l)*3)];
                            pixel_point[0] = pixel[0];
                            pixel_point[1] = pixel[1];
                            pixel_point[2] = pixel[2];
                        }
                    }
                }
                x +=font[c-'A'].width +2;
            }else if(c ==' '){
                x +=10;
            }
        }
        y +=34;
    }
    FILE *out_file =fopen(argv[2],"wb");
    unsigned char out_header[18] ={0};
    out_header[2] =2;
    out_header[12] =(image.width & 0xFF);
    out_header[13] =(image.width >> 8);
    out_header[14] =(image.height & 0xFF);
    out_header[15] =(image.height >> 8);
    out_header[16] =24;

    fwrite(out_header, sizeof(unsigned char),18,out_file);
    for(int y =image.height-1;y>= 0;y--){
        unsigned char *row =&image.data[y *image.byte_string];
        fwrite(row,sizeof(unsigned char),image.byte_string, out_file);
    }
    fclose(out_file);
    for(int i=0;i<26;i++){
        free(font[i].data);
    }
    free(image.data);
    for(int i=0;i<up+down;i++){
        free(text_on_foto[i]);
    }
    free(text_on_foto);

    return 0;
}
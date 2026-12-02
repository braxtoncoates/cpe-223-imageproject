#include <stdio.h>
#include "image_processing.h"
#include "image_io.h"
#include <stdlib.h>

void lowpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char lowpass_image[MAX_HEIGHT][MAX_WIDTH], int height, int width, int random_num){
    int pixel_sum = 0;
    int kernel_size = (2 * random_num + 1) * (2 * random_num + 1);

    for (int i = 0 ; i < height ; i++){
        for (int j = 0 ; j < width ; j++){
            pixel_sum = 0;

            for (int r = -random_num; r <= random_num; r++){
                for (int c = -random_num; c <= random_num; c++){

                    int new_r = i + r;
                    int new_c = j + c;

                    if (new_r < 0){
                        new_r =0;
                    }
                    if (new_r >= height){
                        new_r = height - 1;
                    }
                    if (new_c < 0){
                        new_c = 0;
                    }
                    if (new_c >= width){
                        new_c = width - 1;
                    }
                    pixel_sum += image [new_r][new_c];

                }
            }

            lowpass_image[i][j] = pixel_sum/kernel_size;
        }
    }

}

void highpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char highpass_image [MAX_HEIGHT][MAX_WIDTH], unsigned char lowpass_image [MAX_HEIGHT][MAX_WIDTH], int height, int width, int random_num){
//debugging stuff for fixed kernel:
    //int pixel_sum = 0;
    //int kernel[3][3] = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};
    int r, c;

//going through each pixel by row in height and column by width.
    for (int i =0; i <height; i++){
            //printf("next row!\n");    //confirming looping is correct
        for (int j=0; j< width; j++){
            //printf("next pixel!\n");  //confirming looping is correct

//highpass image processing method of subtracting the lowpass filtered image from the regular image. essentially reversing the effects of lowpass.
            highpass_image [i][j] = image[i][j] - lowpass_image[i][j];
//making sure that the pixels are within grayscale range, if not then assign it manually for min and max values.
            if(highpass_image[i][j]>255){
                highpass_image [i][j] = 255;
            }
            else if (highpass_image [i][j] < 0){
                highpass_image [i][j] = 0;
            }
            //printf("%d ", highpass_image[i][j]);      //confirming that image comes out correctly mathematically
        }
    }
}



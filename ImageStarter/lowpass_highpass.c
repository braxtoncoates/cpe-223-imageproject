/*
 * Lowpass_highpass.c - Task #1.1 & 1.2: lowpass and highpass filtering
 * CPE 223 - Course Project
 * River Bass
 */


#include <stdio.h>
#include "lowpass_highpass.h"
#include "image_io.h"
#include <stdlib.h>


// lowpass function
void lowpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char lowpass_image[MAX_HEIGHT][MAX_WIDTH], int height, int width, int random_num){
// initialize sum for pixels for later calculations and calculate the kernel size based on the randomly generated kernel number
    int pixel_sum = 0;
    int kernel_size = (2 * random_num + 1) * (2 * random_num + 1);

// first two loops to go through the image pixel by pixel through image based on height and width
    for (int i = 0 ; i < height ; i++){
        for (int j = 0 ; j < width ; j++){
            pixel_sum = 0;

// second two loops to go through the surrounding pixels based on random number generated kernel and avoiding any borders.
            for (int r = -random_num; r <= random_num; r++){
                for (int c = -random_num; c <= random_num; c++){

// create new row index and column index based on the current pixel in the image and the current pixel in the kernel.
                    int new_r = i + r;
                    int new_c = j + c;

// checking the new row and new column index to make sure that the pixel location exists for rows and columns, if its less than 0 in index,
// it gets assigned to the 0th index and if its beyond the border, or further than the height or width declaration, it is assigned to the furthest
// indexable integer for both rows and columns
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

// at the end of each border check, add the value of the pixel of the image for later calculation
                    pixel_sum += image [new_r][new_c];

                }
            }
// after the kernel loops have been gone through and added together, divide them by the kernel size to get the average and assign it to the current pixel index.
            lowpass_image[i][j] = pixel_sum/kernel_size;
        }
    }

}


// highpass function
void highpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char highpass_image [MAX_HEIGHT][MAX_WIDTH], unsigned char lowpass_image [MAX_HEIGHT][MAX_WIDTH], int height, int width){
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
            int new_pixel = image[i][j] - lowpass_image[i][j];
            new_pixel = new_pixel + 128;        // adding 128 to give middle ground in grayscale, gets rid of inverted image from the subtraction method

//making sure that the pixels are within grayscale range, if not then assign it manually for min and max values.
            if(new_pixel>255){
                new_pixel = 255;
            }

            else if (new_pixel < 0){
                new_pixel = 0;
            }
            highpass_image [i][j] = (unsigned char)new_pixel;
            //printf("%d ", highpass_image[i][j]);      //confirming that image comes out correctly mathematically
        }
    }
}



#include <stdio.h>
#include "image_processing.h"

void lowpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char out_image[MAX_HEIGHT][MAX_WIDTH], int height, int width){
    int pixel_sum = 0;
    for (int i = 0 ; i < height ; i++){
        for (int j = 0 ; j < width ; j++){
            pixel_sum = 0;

            for (int r = -1; r <= 1; r++){
                for (int c = -1; c <= 1; c++){
                    int nr = i + r;
                    int nc = j + c;

                    if (nr < 0){
                        nr =0;
                    }
                    if (nr >= height){
                        nr = height - 1;
                    }
                    if (nc < 0){
                        nc = 0;
                    }
                    if (nc >= width){
                        nc = width - 1;
                    }
                    pixel_sum += image [nr][nc];

                }
            }

            out_image[i][j] = pixel_sum/9;
        }
    }

}

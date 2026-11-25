#ifndef IMAGE_PROCESSING_H_INCLUDED
#define IMAGE_PROCESSING_H_INCLUDED
#include "image_io.h"

void lowpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char out_image[MAX_HEIGHT][MAX_WIDTH], int height, int width);


#endif // IMAGE_PROCESSING_H_INCLUDED

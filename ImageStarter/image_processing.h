#ifndef IMAGE_PROCESSING_H_INCLUDED
#define IMAGE_PROCESSING_H_INCLUDED
#include "image_io.h"

// header file for image processing functions. lowpass, highpass, kmeans, and histogram
void lowpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char lowpass_image[MAX_HEIGHT][MAX_WIDTH], int height, int width, int random_num);

void highpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char highpass_image[MAX_HEIGHT][MAX_WIDTH], unsigned char lowpass_image[MAX_HEIGHT][MAX_WIDTH], int height, int width, int random_num);

#endif // IMAGE_PROCESSING_H_INCLUDED

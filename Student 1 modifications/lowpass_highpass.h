
/*
 * Lowpass_highpass.h - Task #1.1 & 1.2: lowpass and highpass filtering - header file
 * CPE 223 - Course Project
 * River Bass
 */

#ifndef LOWPASS_HIGHPASS_H_INCLUDED
#define LOWPASS_HIGHPASS_H_INCLUDED
#include "image_io.h"

// header file for image processing functions: lowpass, highpass
void lowpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char lowpass_image[MAX_HEIGHT][MAX_WIDTH], int height, int width, int random_num);

void highpass(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char highpass_image[MAX_HEIGHT][MAX_WIDTH], unsigned char lowpass_image[MAX_HEIGHT][MAX_WIDTH], int height, int width);

#endif // LOWPASS_HIGHPASS_H_INCLUDED

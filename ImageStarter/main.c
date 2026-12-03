/*
 * main.c
 * CPE 223 - Engineering Programming II, Fall 2026
 *
 * main file that calls lowpass_highpass.c, lowpass_highpass.h, histogram.c, and kmeans.c
 *
 * Shows how to use image_io:
 *   readImage()  loads a JPG, PNG, BMP or PGM file into a 2D array (grayscale)
 *   writeImage() saves a 2D array as a PNG, JPG or BMP file
 * River Bass
 * Braxton Coates
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "image_io.h"
#include "lowpass_highpass.h"

/* static: image arrays are too large for local (stack) variables */
static unsigned char image[MAX_HEIGHT][MAX_WIDTH];
static unsigned char lowpass_image [MAX_HEIGHT][MAX_WIDTH];
static unsigned char kmeans_image [MAX_HEIGHT][MAX_WIDTH];
static unsigned char highpass_image [MAX_HEIGHT][MAX_WIDTH];
static unsigned char histogram_image [MAX_HEIGHT][MAX_WIDTH];

void kmeans_segment(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char out_image[MAX_HEIGHT][MAX_WIDTH], int height, int width, int k);
void histogram_equalize(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char out_image[MAX_HEIGHT][MAX_WIDTH], int height, int width);

int main(void)
{
    /* Declare */
    char filename[100];
    int width, height;
    int random_num;

    /* Input: read the image file */
    printf("Image file (e.g. images/cat.jpg): ");
    scanf("%99s", filename);
    if (!readImage(filename, image, &width, &height)) {
        return 1;
    }

    /* Process: the image is now a 2D array of pixels, 0 (black) to 255 (white) */
    printf("Loaded %s: %d x %d pixels\n", filename, width, height);
    printf("Top-left pixel:  %d\n", image[0][0]);
    printf("Center pixel:    %d\n", image[height / 2][width / 2]);

    srand((unsigned)time(NULL));

    // generate random number for the kernel size used in lowpass and highpass (1-6) - RB
    random_num = (rand() % 6) + 1;



    //tell the user what the randomly generated kernel size is
    printf("lowpass and highpass kernel size is: %d x %d\n\n", random_num, random_num);



    //taking image after grayscale processing and sending it to lowpass function, then receives output image as lowpass_image
    lowpass(image, lowpass_image, height, width, random_num);

    // taking image after grayscale processing and sending it to highpass function, then recieves output image as highpass_image (DEPENDENT ON LOWPASS FUNCTION)
    highpass(image, highpass_image, lowpass_image, height, width);

    // taking image after grayscale processing and sending it to kmeans_segment function in kmeans.c, then receives output image as kmeans_image
    kmeans_segment(image, kmeans_image, height, width, 3);

    // taking image after grayscale processing and sending it to histogram_equalize function in histogram.c, then recieves output image as histogram_image
    histogram_equalize(image, histogram_image, height, width);



    /* Output: save all of the images (the extension picks the format) */

    if (!writeImage("output/result2.png", image, width, height)) {
        return 1;
    }
    if (!writeImage("output/result_test_lowpass.png", lowpass_image, width, height)) {
        return 1;
    }
    if (!writeImage("output/result_test_kmeans.png", kmeans_image, width, height)) {
        return 1;
    }
    if (!writeImage("output/result_test_highpass.png", highpass_image, width, height)) {
        return 1;
    }
    if (!writeImage("output/result_test_histogram.png", histogram_image, width, height)) {
        return 1;
    }


    printf("Saved each output in output folder as:\noutput/result_test_lowpass.png\noutput/result_test_kmeans.png\noutput/result_test_highpass.png\noutput/result_test_histogram.png\n");

    return 0;
}

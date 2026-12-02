/*
 * main.c - Example: read an image and save it
 * CPE 223 - Engineering Programming II, Fall 2026
 *
 * Shows how to use image_io:
 *   readImage()  loads a JPG, PNG, BMP or PGM file into a 2D array (grayscale)
 *   writeImage() saves a 2D array as a PNG, JPG or BMP file
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "image_io.h"
#include "image_processing.h"

/* static: image arrays are too large for local (stack) variables */
static unsigned char image[MAX_HEIGHT][MAX_WIDTH];
static unsigned char lowpass_image [MAX_HEIGHT][MAX_WIDTH];
static unsigned char kmeans_image [MAX_HEIGHT][MAX_WIDTH];
static unsigned char histogram_image [MAX_HEIGHT][MAX_WIDTH];

void kmeans_segment(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char out_image[MAX_HEIGHT][MAX_WIDTH], int height, int width, int k);
void histogram_equalize(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char out_image[MAX_HEIGHT][MAX_WIDTH], int height, int width);

int main(void)
{
    /* Declare */
    char filename[100];
    int width, height;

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
    lowpass(image, lowpass_image, height, width);
    kmeans_segment(image, kmeans_image, height, width, 3);
    histogram_equalize(image, histogram_image, height, width);

    /* Output: save the image (the extension picks the format) */

    if (!writeImage("output/result2.png", image, width, height)) {
        return 1;
    }
    if (!writeImage("output/result_test_lowpass.png", lowpass_image, width, height)) {
        return 1;
    }
    if (!writeImage("output/result_test_kmeans.png", kmeans_image, width, height)) {
        return 1;
    }
    if (!writeImage("output/result_test_histogram.png", histogram_image, width, height)) {
        return 1;
    }

    printf("Saved each output in output folder.");

    return 0;
}

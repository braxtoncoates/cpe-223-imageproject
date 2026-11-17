/*
 * main.c - Example: read an image and save it
 * CPE 223 - Engineering Programming II, Fall 2026
 *
 * Shows how to use image_io:
 *   readImage()  loads a JPG, PNG, BMP or PGM file into a 2D array (grayscale)
 *   writeImage() saves a 2D array as a PNG, JPG or BMP file
 */

#include <stdio.h>
#include "image_io.h"

/* static: image arrays are too large for local (stack) variables */
static unsigned char image[MAX_HEIGHT][MAX_WIDTH];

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


    /* Output: save the image (the extension picks the format) */
    if (!writeImage("output/result2.png", image, width, height)) {
        return 1;
    }
    printf("Saved output/result2.png\n");

    return 0;
}

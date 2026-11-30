/*
 * histogram.c - Task #1.3: Histogram equalization of grayscale images
 * CPE 223 - Course Project
 */

#include "image_io.h"

#define LEVELS 256

/*
 * Equalize the histogram of image and store the result in out_image.
 * Steps:
 *   1. count pixels at each intensity
 *   2. probability = count / total pixels
 *   3. cumulative probability
 *   4. new intensity = floor(cumulative probability * 255)
 */
void histogram_equalize(unsigned char image[MAX_HEIGHT][MAX_WIDTH], unsigned char out_image[MAX_HEIGHT][MAX_WIDTH], int height, int width)
{
    long count[LEVELS] = {0};
    unsigned char map[LEVELS];
    long total = (long)height * width;
    long cumulative = 0;
    int r, c, i;

    /* Step 1: count pixels per intensity */
    for (r = 0; r < height; r++) {
        for (c = 0; c < width; c++) {
            count[image[r][c]]++;
        }
    }

    /* Steps 2-4: cumulative probability scaled to 0-255 and floored.
     * (cumulative * 255) / total uses integer division = floor,
     * which avoids floating-point rounding errors. */
    for (i = 0; i < LEVELS; i++) {
        cumulative += count[i];
        map[i] = (unsigned char)((cumulative * (LEVELS - 1)) / total);
    }

    /* Apply the mapping to every pixel */
    for (r = 0; r < height; r++) {
        for (c = 0; c < width; c++) {
            out_image[r][c] = map[image[r][c]];
        }
    }
}

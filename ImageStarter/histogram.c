/*
 * histogram.c - Task #1.3: Histogram equalization of grayscale images
 * CPE 223 - Course Project
 *
 * spread the intensities out so they use the full 0-255 range,
 * which increases contrast. Each old intensity is replaced by a new one
 * based on what fraction of the image is as dark or darker
 */

#include "image_io.h"    /* MAX_WIDTH, MAX_HEIGHT */

#define LEVELS 256       /* possible intensities for 8-bit grayscale: 0..255 */

/*
 * Equalize the histogram of image and store the result in out_image.
 *   1. count pixels at each intensity
 *   2. probability = count / total pixels
 *   3. cumulative probability
 *   4. new intensity = floor(cumulative probability * 255)
 */
void histogram_equalize(unsigned char image[MAX_HEIGHT][MAX_WIDTH],
                        unsigned char out_image[MAX_HEIGHT][MAX_WIDTH],
                        int height, int width)
{
    long count[LEVELS] = {0};           /* count[i] = number of pixels with intensity i */
    unsigned char map[LEVELS];          /* lookup table: old intensity -> new intensity */
    long total = (long)height * width;  /* total pixels (long: a 1024x1024 image has ~1M) */
    long cumulative = 0;                /* running total of pixels with intensity <= i  */
    int r, c, i;

    /* Step 1: count pixels per intensity (build the histogram).
     * The pixel's value is used directly as the index into count[]. */
    for (r = 0; r < height; r++) {
        for (c = 0; c < width; c++) {
            count[image[r][c]]++;
        }
    }

    /* build the lookup table, one intensity at a time
     *
     * Rather than computing probabilities as decimals, keep everything in
     * whole pixel counts. "cumulative / total" would be the cumulative
     * probability, so
     *     cumulative probability * 255  ==  (cumulative * 255) / total
     * division is int division, which drops the fraction.
     */
    for (i = 0; i < LEVELS; i++) {
        cumulative += count[i];                                  /* pixels <= intensity i */
        map[i] = (unsigned char)((cumulative * (LEVELS - 1)) / total);  /* new value, 0-255 */
    }

    /* Apply the lookup table: replace every pixel by its new intensity.
     * The input image is not modified; the result goes in out_image. */
    for (r = 0; r < height; r++) {
        for (c = 0; c < width; c++) {
            out_image[r][c] = map[image[r][c]];
        }
    }
}

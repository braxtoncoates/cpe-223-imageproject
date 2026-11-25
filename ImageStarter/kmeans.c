
/*
 * kmeans.c - Grayscale segmentation using 1D K-Means
 * CPE 223 - Course Project, Task #2
 */

#include <stdlib.h>
#include <math.h>
#include "image_io.h"

#define KMEANS_MAX_K     16
#define KMEANS_MAX_ITER  100

/* Return the index of the centroid closest to value (|value - centroid|). */
static int nearest_centroid(double value, const double centroids[], int k)
{
    int best = 0;
    double best_dist = fabs(value - centroids[0]);
    int c;

    for (c = 1; c < k; c++) {
        double d = fabs(value - centroids[c]);
        if (d < best_dist) {
            best_dist = d;
            best = c;
        }
    }
    return best;
}

/* Step 1: pick K distinct random pixel values as the starting centroids. */
static void init_centroids(unsigned char image[MAX_HEIGHT][MAX_WIDTH],
                           int height, int width, double centroids[], int k)
{
    int c, i, attempts;

    for (c = 0; c < k; c++) {
        int duplicate;
        attempts = 0;
        do {
            int r = rand() % height;
            int col = rand() % width;
            centroids[c] = image[r][col];

            duplicate = 0;
            for (i = 0; i < c; i++) {
                if (centroids[i] == centroids[c]) {
                    duplicate = 1;
                    break;
                }
            }
            attempts++;
        } while (duplicate && attempts < 1000);

        /* Image has fewer than K distinct values: spread evenly instead */
        if (duplicate) {
            centroids[c] = (255.0 * c) / (k > 1 ? k - 1 : 1);
        }
    }
}

/*
 * Segment image into k clusters by pixel intensity.
 * Every pixel in out_image is replaced by the (rounded) mean of its cluster.
 * Call srand() once in main before using this.
 */
void kmeans_segment(unsigned char image[MAX_HEIGHT][MAX_WIDTH],
                    unsigned char out_image[MAX_HEIGHT][MAX_WIDTH],
                    int height, int width, int k)
{
    static unsigned char label[MAX_HEIGHT][MAX_WIDTH];
    double centroids[KMEANS_MAX_K];
    double sum[KMEANS_MAX_K];
    long   count[KMEANS_MAX_K];
    int r, col, c, iter;

    if (k < 1) k = 1;
    if (k > KMEANS_MAX_K) k = KMEANS_MAX_K;

    /* Step 1: initialize K random centroids */
    init_centroids(image, height, width, centroids, k);

    for (iter = 0; iter < KMEANS_MAX_ITER; iter++) {
        int changed = 0;

        for (c = 0; c < k; c++) {
            sum[c] = 0.0;
            count[c] = 0;
        }

        /* Step 2: assign each pixel to the nearest centroid */
        for (r = 0; r < height; r++) {
            for (col = 0; col < width; col++) {
                int best = nearest_centroid(image[r][col], centroids, k);
                label[r][col] = (unsigned char)best;
                sum[best] += image[r][col];
                count[best]++;
            }
        }

        /* Step 3: recompute each centroid as the mean of its pixels */
        for (c = 0; c < k; c++) {
            if (count[c] > 0) {
                double mean = sum[c] / count[c];
                if (fabs(mean - centroids[c]) > 1e-6) {
                    changed = 1;
                }
                centroids[c] = mean;
            }
            /* empty cluster: keep its old centroid */
        }

        /* Step 4: stop when centroids stop changing */
        if (!changed) {
            break;
        }
    }

    /* Replace every pixel with the mean of its cluster */
    for (r = 0; r < height; r++) {
        for (col = 0; col < width; col++) {
            out_image[r][col] = (unsigned char)(centroids[label[r][col]] + 0.5);
        }
    }
}

/*
 * kmeans.c - Grayscale segmentation using 1D K-Means
 * CPE 223 - Course Project, Task #2
 *
 */

#include <stdlib.h>      /* rand() */
#include <math.h>        /* fabs() */
#include "image_io.h"    /* MAX_WIDTH, MAX_HEIGHT */

#define KMEANS_MAX_K     16    /* size of the centroid arrays; K is clamped to this */
#define KMEANS_MAX_ITER  100   /* safety cap so the loop always ends */

/*
 * Distance step: which centroid is closest to this pixel value?
 * distance is just |value - centroid|.
 * Returns the INDEX (0..k-1) of the closest centroid, i.e. the cluster number.
 */
static int nearest_centroid(double value, const double centroids[], int k)
{
    int best = 0;                                 /* assume cluster 0 is closest */
    double best_dist = fabs(value - centroids[0]);
    int c;

    for (c = 1; c < k; c++) {                     /* check others */
        double d = fabs(value - centroids[c]);
        if (d < best_dist) {                      /* closer = new best */
            best_dist = d;
            best = c;
        }
    }
    return best;
}

/*
 * Step 1 of K-Means: choose K starting centroids.
 * Each one is the value of a randomly chosen pixel. Using real pixel values
 * (instead of random numbers 0-255) guarantees every start lies inside the
 * range of the image. Values must be distinct, otherwise two clusters would
 * be identical and one would stay empty forever.
 */
static void init_centroids(unsigned char image[MAX_HEIGHT][MAX_WIDTH],
                           int height, int width, double centroids[], int k)
{
    int c, i, attempts;

    for (c = 0; c < k; c++) {
        int duplicate;
        attempts = 0;
        do {
            int r = rand() % height;              /* random row    */
            int col = rand() % width;             /* random column */
            centroids[c] = image[r][col];         /* its intensity is the centroid */

            /* check against the centroids already chosen */
            duplicate = 0;
            for (i = 0; i < c; i++) {
                if (centroids[i] == centroids[c]) {
                    duplicate = 1;
                    break;
                }
            }
            attempts++;
        } while (duplicate && attempts < 1000);   /* retry until distinct (or give up) */

        /* Gave up: the image has fewer than K distinct intensities
         * (e.g. a flat image). Fall back to evenly spaced values 0..255. */
        if (duplicate) {
            centroids[c] = (255.0 * c) / (k > 1 ? k - 1 : 1);
        }
    }
}

/*
 * Segment image into k clusters by pixel intensity.
 * Every pixel in out_image is replaced by the (rounded) mean of its cluster.
 * Call srand() once in main before using this, or the random starts
 * will be the same every run.
 */
void kmeans_segment(unsigned char image[MAX_HEIGHT][MAX_WIDTH],
                    unsigned char out_image[MAX_HEIGHT][MAX_WIDTH],
                    int height, int width, int k)
{
    /* label[r][c] = which cluster pixel (r,c) currently belongs to.
     * static: too big for the stack (1 MB). */
    static unsigned char label[MAX_HEIGHT][MAX_WIDTH];
    double centroids[KMEANS_MAX_K];   /* current mean of each cluster          */
    double sum[KMEANS_MAX_K];         /* running total of intensities per cluster */
    long   count[KMEANS_MAX_K];       /* number of pixels per cluster          */
    int r, col, c, iter;

    /* keep K in a valid range so the arrays above are never overrun */
    if (k < 1) k = 1;
    if (k > KMEANS_MAX_K) k = KMEANS_MAX_K;

    /* Step 1: initialize K random centroids */
    init_centroids(image, height, width, centroids, k);

    /* Steps 2-4 repeat until the centroids settle (or MAX_ITER is reached) */
    for (iter = 0; iter < KMEANS_MAX_ITER; iter++) {
        int changed = 0;              /* did any centroid move this round? */

        /* reset the accumulators for this round */
        for (c = 0; c < k; c++) {
            sum[c] = 0.0;
            count[c] = 0;
        }

        /* Step 2: assign each pixel to the nearest centroid.
         * While we are visiting each pixel anyway, also add it to its
         * cluster's sum/count so step 3 needs no second pass over the image. */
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
                if (fabs(mean - centroids[c]) > 1e-6) {   /* moved more than a hair? */
                    changed = 1;
                }
                centroids[c] = mean;
            }
            /* empty cluster: no pixels = would divide by zero, so keep old centroid */
        }

        /* Step 4: if no centroid moved, assignments won't change either = done */
        if (!changed) {
            break;
        }
    }

    /* Output: paint each pixel with its cluster's mean.
     * +0.5 before the (unsigned char) cast rounds to nearest instead of truncating.
     * label[][] still holds the assignments from the final iteration. */
    for (r = 0; r < height; r++) {
        for (col = 0; col < width; col++) {
            out_image[r][col] = (unsigned char)(centroids[label[r][col]] + 0.5);
        }
    }
}

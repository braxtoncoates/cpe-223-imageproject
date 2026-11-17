CPE 223 - Image Processing Project: Starter Example
===================================================

OPEN AND RUN
  1. Unzip this folder (do not run it from inside the zip).
  2. Double-click ImageProject.cbp, or in Code::Blocks: File > Open > ImageProject.cbp
  3. Press F9 (Build and run) and type  images/cat.jpg
  4. Open output/result.png in any image viewer.

FILES
  main.c         example: read an image, print some pixels, save it
  image_io.h/.c  readImage(), writeImage(), clampPixel() - do not change
  stb_image.h, stb_image_write.h
                 public-domain image libraries used by image_io.c - do not change
  images/        sample images: cat.jpg, camera.png, moon.png, coins.jpg
  output/        save your results here

USING IMAGES
  readImage("images/cat.jpg", image, &width, &height);
      loads JPG, PNG, BMP or PGM (up to 1024 x 1024), always as grayscale
  writeImage("output/result.png", image, width, height);
      saves the array; the extension picks the format (.png, .jpg or .bmp)
  image[row][col] is one pixel: 0 = black, 255 = white
  clampPixel(value) keeps a computed value inside 0-255

YOUR JOB
  Design the rest of the program yourselves: your own .h/.c modules,
  functions, structs, menu and input checking. Add each new file to the
  Code::Blocks project ("Add file to project") and commit it to Git.

CREDITS
  stb_image / stb_image_write: Sean Barrett, public domain (github.com/nothings/stb)
  Sample images from scikit-image: cat "Chelsea" (CC0, Stefan van der Walt),
  camera (CC0, Lav Varshney), moon (public domain, NASA),
  coins (Brooklyn Museum, no known copyright restrictions).

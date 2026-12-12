# Colorblindness Scorer

## Description

**version 1.0**

This program scores color combinations based on their distinguishability to those with colorblindness. The program takes in an image file containing the colors involved, along with parameters for output and also flagging color. The output shows where the color conflicts occur, considering all possible combinations against each other, and also lists the colors it has flagged in a text file. It is advisable to run only non-anti-aliased images through the program. 

Output file format:
```
r: 23 g: 1 b: 3 and r: 49 g: 1: b: 3 
...
```


## Developer

Irfan Srichai

## Example

This program depends on [ImageMagick](https://imagemagick.org/) to parse and manipulate images. Binaries for ImageMagick can be found [here](https://imagemagick.org/download). 

A makefile is not provided. 

This program is also written according to the C++20 standard, and requires a compiler supporting such. 

With MSYS2 and a g++ toolchain with ImageMagick installed, compilation and execution is as follows:
```
g++ -std=c++20 *.cpp -o main.exe ((pkg-config --cflags --libs Magick++) -split '\s+')
./main.exe
```

Here is an example of the program running:

Command Line:
```
Specify an input image to read: testimage.png
Specify an output txt to write: output.txt
Specify an output image to write: output.png
Specify a flag color (format as "#rrggbbaa"). Defaults to #ff00ff: 
Reading image colors...
Color count: 18
Generating cartesian product...
Matching colors...
Writing colors...
Problem colors written to output.txt.
```

testimage.png
![alt text](image-1.png)

output.png
![alt text](image-2.png)
(Flags due to Anti-Aliasing)

output.txt
```
Flagged Color Combinations: 
r: 9.32913, g: 13.1889, b: 22.5734 and r: 14.0418, g: 17.0159, b: 36.8165
r: 9.32913, g: 13.1889, b: 22.5734 and r: 17.3713, g: 20.0593, b: 30.3641
r: 9.32913, g: 13.1889, b: 22.5734 and r: 18.3219, g: 21.4911, b: 42.2473
r: 9.32913, g: 13.1889, b: 22.5734 and r: 21.6307, g: 24.6687, b: 55.7093
r: 9.32913, g: 13.1889, b: 22.5734 and r: 27.7408, g: 26.5314, b: 69.773
r: 9.32913, g: 13.1889, b: 22.5734 and r: 34.6313, g: 37.7818, b: 43.6019
r: 9.32913, g: 13.1889, b: 22.5734 and r: 35.5292, g: 29.3037, b: 48.002
r: 14.0418, g: 17.0159, b: 36.8165 and r: 17.3713, g: 20.0593, b: 30.3641
r: 14.0418, g: 17.0159, b: 36.8165 and r: 18.3219, g: 21.4911, b: 42.2473
r: 14.0418, g: 17.0159, b: 36.8165 and r: 21.6307, g: 24.6687, b: 55.7093
r: 14.0418, g: 17.0159, b: 36.8165 and r: 27.7408, g: 26.5314, b: 69.773
r: 14.0418, g: 17.0159, b: 36.8165 and r: 32.5225, g: 34.0094, b: 82.2431
r: 14.0418, g: 17.0159, b: 36.8165 and r: 34.6313, g: 37.7818, b: 43.6019
r: 14.0418, g: 17.0159, b: 36.8165 and r: 35.5292, g: 29.3037, b: 48.002
r: 14.0418, g: 17.0159, b: 36.8165 and r: 43.9715, g: 50.9484, b: 67.9972
r: 17.3713, g: 20.0593, b: 30.3641 and r: 18.3219, g: 21.4911, b: 42.2473
r: 17.3713, g: 20.0593, b: 30.3641 and r: 21.6307, g: 24.6687, b: 55.7093
r: 17.3713, g: 20.0593, b: 30.3641 and r: 27.7408, g: 26.5314, b: 69.773
r: 17.3713, g: 20.0593, b: 30.3641 and r: 32.5225, g: 34.0094, b: 82.2431
r: 17.3713, g: 20.0593, b: 30.3641 and r: 34.6313, g: 37.7818, b: 43.6019
r: 17.3713, g: 20.0593, b: 30.3641 and r: 35.5292, g: 29.3037, b: 48.002
r: 17.3713, g: 20.0593, b: 30.3641 and r: 43.9715, g: 50.9484, b: 67.9972
r: 18.3219, g: 21.4911, b: 42.2473 and r: 21.6307, g: 24.6687, b: 55.7093
r: 18.3219, g: 21.4911, b: 42.2473 and r: 27.7408, g: 26.5314, b: 69.773
r: 18.3219, g: 21.4911, b: 42.2473 and r: 32.5225, g: 34.0094, b: 82.2431
r: 18.3219, g: 21.4911, b: 42.2473 and r: 34.6313, g: 37.7818, b: 43.6019
r: 18.3219, g: 21.4911, b: 42.2473 and r: 35.5292, g: 29.3037, b: 48.002
r: 18.3219, g: 21.4911, b: 42.2473 and r: 38.0349, g: 35.0045, b: 81.3232
r: 18.3219, g: 21.4911, b: 42.2473 and r: 43.9715, g: 50.9484, b: 67.9972
r: 21.6307, g: 24.6687, b: 55.7093 and r: 27.7408, g: 26.5314, b: 69.773
r: 21.6307, g: 24.6687, b: 55.7093 and r: 32.5225, g: 34.0094, b: 82.2431
r: 21.6307, g: 24.6687, b: 55.7093 and r: 34.6313, g: 37.7818, b: 43.6019
r: 21.6307, g: 24.6687, b: 55.7093 and r: 35.5292, g: 29.3037, b: 48.002
r: 21.6307, g: 24.6687, b: 55.7093 and r: 38.0349, g: 35.0045, b: 81.3232
r: 21.6307, g: 24.6687, b: 55.7093 and r: 43.9715, g: 50.9484, b: 67.9972
r: 27.7408, g: 26.5314, b: 69.773 and r: 32.5225, g: 34.0094, b: 82.2431
r: 27.7408, g: 26.5314, b: 69.773 and r: 34.6313, g: 37.7818, b: 43.6019
r: 27.7408, g: 26.5314, b: 69.773 and r: 35.5292, g: 29.3037, b: 48.002
r: 27.7408, g: 26.5314, b: 69.773 and r: 38.0349, g: 35.0045, b: 81.3232
r: 27.7408, g: 26.5314, b: 69.773 and r: 43.9715, g: 50.9484, b: 67.9972
r: 32.5225, g: 34.0094, b: 82.2431 and r: 34.6313, g: 37.7818, b: 43.6019
r: 32.5225, g: 34.0094, b: 82.2431 and r: 35.5292, g: 29.3037, b: 48.002
r: 32.5225, g: 34.0094, b: 82.2431 and r: 38.0349, g: 35.0045, b: 81.3232
r: 32.5225, g: 34.0094, b: 82.2431 and r: 43.9715, g: 50.9484, b: 67.9972
r: 32.5225, g: 34.0094, b: 82.2431 and r: 58.4634, g: 68.7952, b: 84.6119
r: 34.6313, g: 37.7818, b: 43.6019 and r: 35.5292, g: 29.3037, b: 48.002
r: 34.6313, g: 37.7818, b: 43.6019 and r: 38.0349, g: 35.0045, b: 81.3232
r: 34.6313, g: 37.7818, b: 43.6019 and r: 43.9715, g: 50.9484, b: 67.9972
r: 35.5292, g: 29.3037, b: 48.002 and r: 38.0349, g: 35.0045, b: 81.3232
r: 35.5292, g: 29.3037, b: 48.002 and r: 43.9715, g: 50.9484, b: 67.9972
r: 38.0349, g: 35.0045, b: 81.3232 and r: 43.9715, g: 50.9484, b: 67.9972
r: 38.0349, g: 35.0045, b: 81.3232 and r: 58.4634, g: 68.7952, b: 84.6119
r: 43.9715, g: 50.9484, b: 67.9972 and r: 58.4634, g: 68.7952, b: 84.6119
```
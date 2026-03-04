# C-Fibonacci-LSB-Steganography-Tool
A C++ tool to embed payloads to 24-bit BMP image using Fibonacci LSB Steganography.
To use, first compile the code using the following command:

`` g++ project.cpp -o project.exe ``

# Usage:
Embed:  ``./project.exe -e <input_bmp> <output_bmp> <input_txt>`` 

Extract: ``./project.exe -d <input_bmp> <output_txt>``

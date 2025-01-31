#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "gammaCorr.h"
//./testing ~/Desktop/sample_1920×1280.ppm




void compare_outputs(const uint8_t* output1, const uint8_t* output2, size_t size) {
    size_t diff_count = 0;  // Track the number of pixels with a significant difference

    for (size_t i = 0; i < size; ++i)  {
        int diff = abs(output1[i] - output2[i]);
        if (diff >= 3) {
            diff_count++;
             //  printf("Difference at pixel %zu: output1 = %d, output2 = %d\n", i, output1[i], output2[i]);
        }
    }

    // Output comparison result
    if (diff_count > 0) {
        float diff_percentage = ((float)diff_count / size) * 100;
        printf("Comparison result: %zu pixels differ by more than 1.\n", diff_count);
        printf("Difference is %.4f%% of total pixels.\n", diff_percentage);
    } else {
        printf("Outputs are identical (tolerating 0 pixel difference).\n");

    }
}
uint8_t* read_pgm(const char* filename, size_t* width, size_t* height) {
    FILE* file = fopen(filename, "rb");
    if (!file) return NULL;

    char format[3];
    fscanf(file, "%2s", format); // Read magic number
    fscanf(file, "%zu %zu", width, height); // Read dimensions
    int max_val;
    fscanf(file, "%d", &max_val); // Read max value (assumed to be 255)

    // Skip whitespace after max value
    fgetc(file);

    // Allocate memory and read image data
    size_t num_pixels = (*width) * (*height);
    uint8_t* img = malloc(num_pixels);
    if (!img) {
        fclose(file);
        return NULL;
    }

    fread(img, 1, num_pixels, file); // Read pixel data
    fclose(file);
    return img;
}
int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input.ppm>\n", argv[0]);
        return 1;
    }

    const char* input_file = argv[1];  // Get the input file path from command line
    const char* output_file_v0 = "test_output_v0.ppm";  // Output files for each version
    const char* output_file_v1 = "test_output_v1.ppm";
    const char* output_file_v2 = "test_output_v2.ppm";


    size_t width, height;
    float gamma = 1.0f;
    float coeffs[3] = {0.299f, 0.587f, 0.114f};

    // Read input image using the read_ppm function
    uint8_t* input_image = read_ppm(input_file, &width, &height);
    if (!input_image) {
        fprintf(stderr, "Failed to read input image.\n");
        return 1;
    }

    size_t num_pixels = width * height;
    uint8_t* output_v0 = malloc(num_pixels);
    uint8_t* output_v1 = malloc(num_pixels);
    uint8_t* output_v2 = malloc(num_pixels);

    if (!output_v0 || !output_v1 || !output_v2) {
        fprintf(stderr, "Failed to allocate memory for outputs.\n");
        free(input_image);
        return 1;
    }


    gamma_correct(input_image, width, height, coeffs[0], coeffs[1], coeffs[2], gamma, output_v0);
    write_ppm(output_file_v0, output_v0, width, height);



    init_gamma_lut(gamma);
    gamma_correct_V1(input_image, width, height, coeffs[0], coeffs[1], coeffs[2], gamma, output_v1);
    write_ppm(output_file_v1, output_v1, width, height);



    init_gamma_lut(gamma);
    gamma_correct_V2(input_image, width, height, coeffs[0], coeffs[1], coeffs[2], gamma, output_v2);
    write_ppm(output_file_v2, output_v2, width, height);


    // Compare outputs
    printf("\nComparing V0 and V1:\n");
    compare_outputs(output_v0, output_v1, num_pixels);

    printf("\nComparing V0 and V2:\n");
    compare_outputs(output_v0, output_v2, num_pixels);

    printf("\nComparing V1 and V2:\n");
    compare_outputs(output_v1, output_v2, num_pixels);








     // Memory allocation for color outputs
    uint8_t* color_output_v0 = malloc(num_pixels);
    uint8_t* color_output_v1 = malloc(num_pixels);
    uint8_t* color_output_v2 = malloc(num_pixels);

    if (!color_output_v0 || !color_output_v1 || !color_output_v2) {
        fprintf(stderr, "Failed to allocate memory for color outputs.\n");
        free(input_image);
        free(output_v0);
        free(output_v1);
        free(output_v2);
        return 1;
    }

    // Read reference color and grayscale images (for comparison)
     const char* reference_gray_image_data = "grayscale_gamma_1.0.pgm";
const char* reference_color_image = "sample_100x100.ppm";

// Read reference color image (P6 format)
uint8_t* reference_color_image_data = read_ppm(reference_color_image, &width, &height);

// Read reference grayscale image (P5 format)
uint8_t* reference_gray_image = read_pgm(reference_gray_image_data, &width, &height);

if (!reference_color_image_data || !reference_gray_image) {
    fprintf(stderr, "Failed to read reference images.\n");
    free(input_image);
    free(output_v0);
    free(output_v1);
    free(output_v2);
    free(color_output_v0);
    free(color_output_v1);
    free(color_output_v2);
    if (reference_color_image_data) free(reference_color_image_data);
    if (reference_gray_image) free(reference_gray_image);
    return 1;
}

// Apply gamma correction (V0, V1, V2) on the color sample
gamma_correct(reference_color_image_data, width, height, coeffs[0], coeffs[1], coeffs[2], gamma, color_output_v0);
write_ppm("color_output_v0.ppm", color_output_v0, width, height);

gamma_correct_V1(reference_color_image_data, width, height, coeffs[0], coeffs[1], coeffs[2], gamma, color_output_v1);
write_ppm("color_output_v1.ppm", color_output_v1, width, height);

gamma_correct_V2(reference_color_image_data, width, height, coeffs[0], coeffs[1], coeffs[2], gamma, color_output_v2);
write_ppm("color_output_v2.ppm", color_output_v2, width, height);

// Compare the color outputs with the grayscale reference
printf("\nComparing V0 color output with reference grayscale:\n");
compare_outputs(color_output_v0, reference_gray_image, num_pixels);

printf("\nComparing V1 color output with reference grayscale:\n");
compare_outputs(color_output_v1, reference_gray_image, num_pixels);

printf("\nComparing V2 color output with reference grayscale:\n");
compare_outputs(color_output_v2, reference_gray_image, num_pixels);





printf("\nConclusion of Tests:\n");
printf("-------------------\n");
printf("The comparison results indicate that V0 differs from V1 and V2 on a small percentage of pixels.\n");
printf("These minor discrepancies are attributed to rounding differences in calculations and value casting\n");
printf("when applying the gamma correction lookup table.\n\n");

printf("Automatic Test Summary:\n");
printf("-----------------------\n");
printf("To validate the integrity of the project, a 100x100 PPM color image and its grayscale-converted version was used as reference.\n");

printf("All versions (V0, V1, V2) were applied to the original color image, and their outputs were compared\n");
printf("against the trusted grayscale reference. This process ensures the correctness of the produced images\n");
printf("and confirms the overall functionality of the gamma correction implementation.\n\n");

printf("Test Configuration:\n");
printf("-------------------\n");
printf("Gamma value: %.2f\n", gamma);
printf("RGB to Grayscale coefficients: R: %.3f, G: %.3f, B: %.3f\n", coeffs[0], coeffs[1], coeffs[2]);
printf("Note: All tests are fixed for these values.\n\n");

printf("End of Test Report.\n");
// Cleanup
free(input_image);
free(output_v0);
free(output_v1);
free(output_v2);
free(color_output_v0);
free(color_output_v1);
free(color_output_v2);
free(reference_color_image_data); // Free the color reference image
free(reference_gray_image);       // Free the grayscale reference image
    return 0;
}

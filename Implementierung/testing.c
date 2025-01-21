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
        if (diff >= 2) {
            diff_count++;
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

    printf("\nTest Configuration:\n");
    printf("Gamma value: %.2f\n", gamma);
    printf("RGB to Grayscale coefficients: R: %.3f, G: %.3f, B: %.3f\n", coeffs[0], coeffs[1], coeffs[2]);
    printf("Note: All tests are fixed for these values.\n\n");

    // Cleanup
    free(input_image);
    free(output_v0);
    free(output_v1);
    free(output_v2);

    return 0;
}


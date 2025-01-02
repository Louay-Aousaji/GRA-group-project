#include <stdio.h>
#include <stdint.h> // For uint8_t, int8_t, etc.
#include <stddef.h> 

float approx_ln(float b) {
    float x = (b-1.00f); // Transformation to improve convergence
    float k;
    float power = 1.00f;
    float sum = 0.00f;
    for (int i =1 ; i<30 ; i++){ // Truncate after 30 terms
        if (i % 2 == 0){
            k=-1.0f/(float)i;
        }
        else {
            k=1.0f/(float)i;
        }
        power = power *x ;
        sum = sum + k * power ;
    }
    return sum ;
}


float approx_exp(float x) {
    float term = 1.0f;  // First term: 1
    float sum = 1.0f;   // Initialize sum with the first term
    float power = x;    // Power of x
    int fact = 1;       // Factorial term

    for (int i = 1; i <= 15; ++i) { // Truncate after 15 terms
        term = power / fact;
        sum += term;
        power *= x;    // Update x^i
        fact *= (i + 1); // Update factorial
    }

    return sum;
}

float float_power(float base, float power) {
    if (base <= 0 || base >= 1) {
        fprintf(stderr, "Error: Base must be between 0 and 1 (exclusive).\n");
        return -1.0f; // Error case
    }

    float ln_base = approx_ln(base);      // Approximate ln(base)
    float exp_result = approx_exp(power * ln_base); // Approximate e^(p * ln(base))
    return exp_result;
}

void gamma_correct(
const uint8_t* img, size_t width, size_t height,
  float a, float b, float c,
  float gamma,
  uint8_t* result,
  int is_grayscale)
{
    size_t num_pixels = width * height;

    if (is_grayscale) {
        for (size_t i = 0; i < num_pixels; ++i) {
            float gray = img[i] / 255.0f;
            float corrected = float_power(gray, gamma) * 255.0f;
            result[i] = (uint8_t)(corrected > 255.0f ? 255.0f : (corrected < 0.0f ? 0.0f : corrected));
        }
    } else {
        for (size_t i = 0; i < num_pixels; ++i) {
            uint8_t r = img[i * 3 + 0];
            uint8_t g = img[i * 3 + 1];
            uint8_t b_ = img[i * 3 + 2];

            float gray = (a * r + b * g + c * b_) / (a + b + c);
            float corrected = float_power(gray / 255.0f, gamma) * 255.0f;

            result[i * 3 + 0] = (uint8_t)(corrected);
            result[i * 3 + 1] = (uint8_t)(corrected);
            result[i * 3 + 2] = (uint8_t)(corrected);
        }
    }
}





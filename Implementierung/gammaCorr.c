#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <stdint.h>
#include <time.h>
// to create an executable run this command : gcc -Wall -Wextra -std=c17 -o gammaCorr gammaCorr.c
// after any changes same command need to be run
// this is the command to enter the input file example
// ./gammaCorr /home/mohamedguitouni/Desktop/input_file.ppm -o output_file.ppm
// the program still doesnt create an output file as the logic is missing but it reads the path Ò



// Default coefficients for grayscale
#define DEFAULT_A 0.299f
#define DEFAULT_B 0.587f
#define DEFAULT_C 0.114f

// Function prototypes
void gamma_correct(const uint8_t* img, size_t width, size_t height, float a, float b, float c, float gamma, uint8_t* result);
void print_help();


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
    uint8_t* result)
{
    size_t num_pixels = width * height;

    for (size_t i = 0; i < num_pixels; ++i) {
        uint8_t r = img[i * 3 + 0];
        uint8_t g = img[i * 3 + 1];
        uint8_t b_ = img[i * 3 + 2];

        float gray = (a * r + b * g + c * b) / (a + b + c);

        // Gammakorrektur mittels Approximation
        float corrected = float_power(gray / 255.0f, gamma) * 255.0f;

        result[i] = (uint8_t)(corrected > 255.0f ? 255.0f : (corrected < 0.0f ? 0.0f : corrected));
            printf("Image loaded: %zu x %zu\n", width, height);
    printf("Image loaded: %zu x %zu\n gamma");

    }

}


void print_help() {
    printf("Help Message\n");
    printf("Usage: gamma_correction [OPTIONS] <input_file>\n");
    printf("\nOptions:\n");
    printf("  -V <number>           Select implementation version (default: 0).\n");
    printf("                         Example: ./gammaCorr -V 1 input_file.ppm -o output_file.ppm\n");
    printf("  -B[<number>]          Benchmark mode with optional repeats (default: 1).\n");
    printf("                         Example: ./gammaCorr -B5 input_file.ppm -o output_file.ppm\n");
    printf("  -o <output_file>      Specify the output file.\n");
    printf("                         Example: ./gammaCorr -o output_file.ppm input_file.ppm\n");
    printf("  --coeffs <a,b,c>      Coefficients for grayscale conversion (default: %.3f,%.3f,%.3f).\n", DEFAULT_A, DEFAULT_B, DEFAULT_C);
    printf("                         Example: ./gammaCorr --coeffs 0.3,0.6,0.1 input_file.ppm -o output_file.ppm\n");
    printf("  --gamma <value>       Gamma correction value (default: 1.0).\n");
    printf("                         Example: ./gammaCorr --gamma 2.2 input_file.ppm -o output_file.ppm\n");
    printf("  -h, --help            Show this help message and exit.\n");
    printf("                         Example: ./gammaCorr --help\n");
}

uint8_t* read_ppm(const char* filename, size_t* width, size_t* height) {
    FILE* file = fopen(filename, "rb");
        printf("Image loaded: %zu x %zu\n", width, height);

    if (!file) {
        fprintf(stderr, "Error: Could not open file %s.\n", filename);
        return NULL;
    }

    char format[3];
    fscanf(file, "%2s", format);
    if (strcmp(format, "P6") != 0) {
        fprintf(stderr, "Error: Unsupported file format (only P6 is supported).\n");
        fclose(file);
        return NULL;
    }

    fscanf(file, "%zu %zu", width, height);
    int max_val;
    fscanf(file, "%d", &max_val);
    fgetc(file); // Consume newline

    size_t num_pixels = (*width) * (*height) * 3; // 3 bytes per pixel (RGB)
    uint8_t* img = malloc(num_pixels);
    if (!img) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        fclose(file);
        return NULL;
    }

    fread(img, 1, num_pixels, file);
    fclose(file);

    return img;
}
void write_ppm(const char* filename, const uint8_t* img, size_t width, size_t height) {
   FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s for writing.\n", filename);
        return;
    }

    fprintf(file, "P6\n%zu %zu\n255\n", width, height);
    printf("Calling write_ppm to save the image...\n");
    size_t num_pixels = width * height *3;
    fwrite(img, 1, num_pixels, file); // Writing RGB data
    fclose(file);

    // Debugging line
    printf("Successfully wrote the image to %s\n", filename);
}
/*int main(int argc, char* argv[]) {
    // Default values
    int implementation = 0; // -V option
    int benchmark_repeats = 0; // -B option
    char* input_file = NULL; // Positional argument
    char* output_file = NULL; // -o option
    float coeffs[3] = {DEFAULT_A, DEFAULT_B, DEFAULT_C}; // --coeffs option
    float gamma = 1.0f; // --gamma option

    // Option definitions for getopt_long
    static struct option long_options[] = {
        {"coeffs", required_argument, 0, 0},
        {"gamma", required_argument, 0, 0},
        {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };

    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, "V:B::o:h", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'V':
                implementation = atoi(optarg);
                break;
            case 'B':
                benchmark_repeats = optarg ? atoi(optarg) : 1;
                break;
            case 'o':
                output_file = optarg;
                break;
            case 'h':
                print_help();
                return 0;
            case 0:
                if (strcmp(long_options[option_index].name, "coeffs") == 0) {
                    sscanf(optarg, "%f,%f,%f", &coeffs[0], &coeffs[1], &coeffs[2]);
                } else if (strcmp(long_options[option_index].name, "gamma") == 0) {
                    gamma = atof(optarg);
                }
                break;
            default:
                fprintf(stderr, "Unknown option. Use --help for usage information.\n");
                return 1;
        }
    }

    // Handle positional argument (input file)
    if (optind < argc) {
        input_file = argv[optind];
    } else {
        fprintf(stderr, "Error: Input file is required. Use --help for usage information.\n");
        return 1;
    }

    // Check required options
    if (!output_file) {
        fprintf(stderr, "Error: Output file is required. Use --help for usage information.\n");
        return 1;
    }

    // Print parsed options for debugging
    printf("Implementation: %d\n", implementation);
    printf("Benchmark repeats: %d\n", benchmark_repeats);
    printf("Input file: %s\n", input_file);
    printf("Output file: %s\n", output_file);
    printf("Coefficients: a=%.3f, b=%.3f, c=%.3f\n", coeffs[0], coeffs[1], coeffs[2]);
    printf("Gamma: %.3f\n", gamma);
	uint8_t* read_file;
        read_file = read_ppm(input_file)
    // TODO: Add file I/O and gamma correction implementation here


    return 0;
}*/


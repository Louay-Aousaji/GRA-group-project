#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <getopt.h>
#include <string.h>
#include <time.h>

// Default coefficients for grayscale
#define DEFAULT_A 0.299f
#define DEFAULT_B 0.587f
#define DEFAULT_C 0.114f

// Function prototypes
void gamma_correct(const uint8_t* img, size_t width, size_t height, float a, float b, float c, float gamma, uint8_t* result);
void print_help();
uint8_t* read_ppm(const char* filename, size_t* width, size_t* height);
void write_ppm(const char* filename, const uint8_t* img, size_t width, size_t height);

int main(int argc, char* argv[]) {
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

    // Read input image
    size_t width, height;
    printf("Reading input file: %s\n", input_file);
    uint8_t* img = read_ppm(input_file, &width, &height);
    if (!img) {
        return 1;
    }

    // Prepare output image buffer
    uint8_t* result_img = malloc(width * height * 3); // RGB data

    // Apply gamma correction
    printf("Applying gamma correction...\n");
    gamma_correct(img, width, height, coeffs[0], coeffs[1], coeffs[2], gamma, result_img);

    // Write output image
    printf("Calling write_ppm to save the image...\n");
    write_ppm(output_file, result_img, width, height);

    // Clean up
    free(img);
    free(result_img);

    return 0;
}

/*void print_help() {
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
}*/



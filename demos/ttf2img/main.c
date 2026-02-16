//
// Created by agmui on 2/11/26.
//


#include "lib/font.h"
#include "lib/rendering/ray_bezier_intersection.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "demos/stb_image_write.h"

#include <locale.h>
#include <math.h>
#include <unistd.h> // access
#include <getopt.h> // getopt
#include <errno.h>

// Source - https://stackoverflow.com/a/230068
// Posted by Graeme Perrow, modified by community. See post 'Timeline' for change history
// Retrieved 2026-02-15, License - CC BY-SA 4.0

#ifdef WIN32
#include <io.h> // access
#define F_OK 0
#define access _access
#endif

enum filetype { png, bmp, tga, jpg, pgm, ppm };

const char *usage_str =
        "Usage: %s [OPTIONS] [FONT FILE]\n"
        "\n"
        "EXAMPLE:\n"
        "    %s -s 20 -o output.png comic.ttf\n"
        "\n"
        "OPTIONS:\n"
        "    -s <font size>            set font size\n"
        "    -o <output file>          output file (supports: png, bmp, tga, jpg, pgm, ppm)\n"
        "    -h                        help text\n";

float font_size = 30;
char *output_file_path = "output.png";
enum filetype output_type = png;

int main(int argc, char *argv[]) {
    int opt;
    while ((opt = getopt(argc, argv, ":s:o:h")) != -1) {
        switch (opt) {
            case 's':
                char *endptr;
                font_size = strtol(optarg, &endptr, 10);
                errno = 0;
                if (optarg == endptr) {
                    fprintf(stderr, "no conversion\n");
                    exit(2);
                } else if (errno) {
                    fprintf(stderr, "parsing error\n");
                    exit(2);
                } else if (*endptr) {
                    fprintf(stderr, "trailing junk %s after number part\n", endptr);
                    exit(2);
                }
                break;
            case 'o':
                output_file_path = optarg;
                size_t len = strlen(optarg);
                char *file_ending = &optarg[len - 3];

                if (strcmp(file_ending, "png") == 0) output_type = png;
                else if (strcmp(file_ending, "bmp") == 0) output_type = bmp;
                else if (strcmp(file_ending, "tga") == 0) output_type = tga;
                else if (strcmp(file_ending, "jpg") == 0) output_type = jpg;
                else if (strcmp(file_ending, "pgm") == 0) output_type = pgm;
                else if (strcmp(file_ending, "ppm") == 0) output_type = ppm;
                else {
                    fprintf(stderr, "unsupported file type %s\n", file_ending);
                    exit(2);
                }
                break;
            case 'h':
                printf(usage_str, argv[0], argv[0]);
                exit(0);
            case ':':
                fprintf(stderr, "option -%c needs a value\n", optopt);
                break;
            case '?':
                fprintf(stderr, "Unrecognised option: -%c\n", optopt);
            default:
                fprintf(stderr, usage_str, argv[0], argv[0]);
                exit(2);
        }
    }

    // optind is for the extra arguments which are not parsed
    if (optind < argc - 1) {
        fprintf(stderr, "too many arguments\n");
        exit(2);
    }
    if (optind != argc - 1) {
        fprintf(stderr, "no font file inputted\n\n");
        fprintf(stderr, usage_str, argv[0], argv[0]);
        exit(2);
    }


    const char *ttf_file_path = argv[optind];
    if (access(ttf_file_path, F_OK)) {
        fprintf(stderr, "%s does not exisit", ttf_file_path);
        exit(1);
    }
    FILE *ttf_file = fopen(ttf_file_path, "rb");
    if (ttf_file == NULL) {
        perror("Error ");
        exit(1);
    }

    setlocale(LC_CTYPE, "");
    ttf_font *f = read_ttf(ttf_file);

    texture_params_t texture_params = {0, f->maxp.numGlyphs, font_size, NULL};

    size_t width = 0;
    size_t height = 0;
    //output to file
    void *output_buff = (output_type == pgm)
                            ? output_texture_gray(f, font_size, &texture_params, &width, &height)
                            : (void *) output_texture_rgb(f, font_size, &texture_params, &width, &height);
    switch (output_type) {
        case png:
            stbi_write_png(output_file_path, width, height, 3, output_buff, 100);
        case bmp:
            stbi_write_bmp(output_file_path, width, height, 3, output_buff);
        case tga:
            stbi_write_tga(output_file_path, width, height, 3, output_buff);
        case jpg:
            stbi_write_jpg(output_file_path, width, height, 3, output_buff, 90);
        case ppm: {
            if (output_buff == NULL)
                exit(1);
            FILE *output_file = fopen(output_file_path, "wb");
            fprintf(output_file, "P6\n%lu %lu\n255\n", width, height);
            fwrite(output_buff, height * width * sizeof(rgb), 1, output_file);
            fclose(output_file);
            free(output_buff);
            break;
        }
        case pgm: {
            if (output_buff == NULL)
                exit(1);
            FILE *output_file = fopen(output_file_path, "wb");
            fprintf(output_file, "P5\n%lu %lu\n255\n", width, height);
            fwrite(output_buff, height * width * sizeof(uint8_t), 1, output_file);
            fclose(output_file);
            free(output_buff);
            break;
        }
    }
    free(texture_params.offset_mapping);
    free_font(f);

    fclose(ttf_file);
    return 0;
}

//
// Created by agmui on 2/9/26.
//

#ifndef TEXT_RENDERING_FONT_VIEWER_ENTRYPOINT_H
#define TEXT_RENDERING_FONT_VIEWER_ENTRYPOINT_H

#include "lib/font.h"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>//TODO: check if its in windows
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


#define HOR_SPD 350
#define VIRT_SPD 350

long screenWidth = 1000;
long screenHeight = 1000;
long start = 0;
long stop = 0;
float font_size = 0;
const int scroll_speed = 60;
const char *ttf_file_path;

extern void render_loop(ttf_font *f);

extern void init(ttf_font *f);

extern void de_init();

Font raylib_font;

const char *help_text =
        "Right click + Drag to move\n"
        "Ctrl + Scroll to zoom\n"
        "Left click on red circles to move points\n"
        "esc to close window\n";

void basic_movement(int *x_offset, int *y_offset, float *font_size) {
    float dt = GetFrameTime();
    Vector2 move = {0, 0};
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_H)) move.x += (HOR_SPD * dt);
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_L)) move.x -= (HOR_SPD * dt);
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_K)) move.y += (VIRT_SPD * dt);
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_J)) move.y -= (VIRT_SPD * dt);


    // -- mouse --
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        Vector2 mouse_delta = GetMouseDelta();
        move.x += mouse_delta.x * (*font_size) / 20;
        move.y += mouse_delta.y * (*font_size) / 20;
    }
    const float mouse_wheel = GetMouseWheelMove();
    if (mouse_wheel != 0) {
        if (IsKeyDown(KEY_LEFT_CONTROL)) *font_size += mouse_wheel * (*font_size) / 20;
        else if (IsKeyDown(KEY_LEFT_SHIFT)) move.x += mouse_wheel * scroll_speed * (*font_size) / 30;
        else move.y += mouse_wheel * scroll_speed * (*font_size) / 30;
    }

    if (*font_size < 1) {
        *font_size = 1;
        return;
    }

    *x_offset += move.x * (30 / *font_size);
    *y_offset += move.y * (30 / *font_size);


    DrawText(help_text, 10, 100, 18, GOLD);
    DrawText(TextFormat("x_offset: %d", *x_offset), 10, 10, 20, GRAY);
    DrawText(TextFormat("y_offset: %d", *y_offset), 10, 40, 20, GRAY);
    DrawText(TextFormat("font_size: %4.2f", *font_size), 10, 70, 20, GRAY);
}

char* bin_name;
void run_raylib(ttf_font *f, const char *ttf_file) {
    // Initialization
    //--------------------------------------------------------------------------------------

    SetTraceLogLevel(LOG_ERROR);

    InitWindow(screenWidth, screenHeight, TextFormat("%s", bin_name));

    // NOTE: Textures/Fonts MUST be loaded after Window initialization (OpenGL context is required)
    raylib_font = LoadFont(ttf_file);//TODO: actaly load in all fonts correctly

    init(f);

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------


    // Main game loop
    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        ClearBackground(BLACK);

        DrawFPS(screenWidth - 80, screenHeight - 20);

        render_loop(f);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    de_init();
    UnloadFont(raylib_font);
    CloseWindow(); // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
}


int parse_pair(char *arg, long *first, long *second) {
    char *endptr;
    *first = strtol(optarg, &endptr, 10);
    errno = 0;
    if (arg == endptr) {
        fprintf(stderr, "no conversion\n");
        return 1;
    } else if (errno) {
        fprintf(stderr, "parsing error\n");
        return 1;
    } else if (*endptr != ':') {
        fprintf(stderr, "invalid format: %s, need two values (ex 0:100)\n", optarg);
        return 1;
    }
    *second = strtol(endptr + 1, &endptr, 10);
    if (arg == endptr) {
        fprintf(stderr, "no conversion\n");
        return 1;
    } else if (errno) {
        fprintf(stderr, "parsing error\n");
        return 1;
    } else if (*endptr) {
        fprintf(stderr, "trailing junk %s after number part\n", endptr);
        return 1;
    }
    return 0;
}

const char *usage_str =
        "Usage: %s [OPTIONS] [FONT FILE]\n"
        "\n"
        "EXAMPLE:\n"
        "    %s -s 20 -r 1280:1024 -c 10:20 comic.ttf\n"
        "\n"
        "OPTIONS:\n"
        "    -s <font size>            set font size\n"
        "    -r <width:height>         window size, default is 1000:1000\n"
        "    -c <start:stop>           range of codepoints/glyf ids to load from start to stop, default is the whole font file\n"
        "    -h                        help text\n";

int main(int argc, char *argv[]) {
    bin_name = argv[0];
    int opt;
    while ((opt = getopt(argc, argv, ":s:r:c:h")) != -1) {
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
            case 'r':
                if (parse_pair(optarg, &screenWidth, &screenHeight))
                    exit(2);

                break;
            case 'c':
                if (parse_pair(optarg, &start, &stop))
                    exit(2);
                if (start < 0 || start >= stop) {
                    fprintf(stderr, "invalid range %ld %ld\n", start, stop);
                    exit(2);
                }
                break;
            case 'h':
                printf(usage_str, argv[0], argv[0]);
                exit(0);
            case ':':
                fprintf(stderr, "option -%c needs a value\n", optopt);
                exit(2);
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

    ttf_file_path = argv[optind];

    if (access(ttf_file_path, F_OK)) {
        fprintf(stderr, "%s does not exisit", ttf_file_path);
        exit(1);
    }
    FILE *ttf_file = fopen(ttf_file_path, "rb");
    if (ttf_file == NULL) {
        perror("Error");
        exit(1);
    }

    setlocale(LC_CTYPE, "");
    ttf_font *f = read_ttf(ttf_file);


    run_raylib(f, ttf_file_path);


    free_font(f);

    fclose(ttf_file);
    return 0;
}

#endif //TEXT_RENDERING_FONT_VIEWER_ENTRYPOINT_H

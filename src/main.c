#include <stdio.h>
#include <unistd.h>

#include "wc.h"


int main(int argc, char **argv) {
    int show_lines = 0;
    int show_words = 0;
    int show_bytes = 0;

    int opt;
    while ((opt = getopt(argc, argv, "lwc")) != -1) {
        switch (opt) {
            case 'l':
                show_lines = 1;
                break;
            case 'w':
                show_words = 1;
                break;
            case 'c':
                show_bytes = 1;
                break;
            default:
                fprintf(stderr, "Usage: %s [-l] [-w] [-c] [files...]\n", argv[0]);
                return 1;
        }
    }

    if (!show_lines && !show_words && !show_bytes) {
        show_lines = show_words = show_bytes = 1;
    }

    if (optind == argc) {
        fprintf(stderr, "Usage: %s [-l] [-w] [-c] [files...]\n", argv[0]);
        return -1;
    }

    struct Res total = {0, 0, 0};
    int many_files = (argc - optind) > 1;

    for (int i = optind; i < argc; i++) {
        const char* path = argv[i];
        struct Res res;

        if ((internal_wc((char *)path, &res)) == -1) {
            fprintf(stderr, "simplewc could not process %s\n", argv[i]);
            continue;
        }
        
        if (show_lines) { printf("%zu ", res.lines); } 
        if (show_words) { printf("%zu ", res.words); }
        if (show_bytes) { printf("%zu ", res.bytes); }
        printf("%s\n", path);
        
        if (many_files) {
            total.lines += res.lines;
            total.words += res.words;
            total.bytes += res.bytes;
        }
    }

    if (many_files) {
        if (show_lines) { printf("%zu ", total.lines); } 
        if (show_words) { printf("%zu ", total.words); }
        if (show_bytes) { printf("%zu ", total.bytes); }
        printf("total\n");
    }

    return 0;

}

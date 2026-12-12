#include "s2html.h"

//The Source to HTML project is a C application that parses a .c source file and converts it 
//into a browser-ready .html document with color-coded syntax highlighting.
//Using lexical analysis and file I/O, it identifies C tokens like keywords, strings,
//and comments while supporting optional line numbering via command-line arguments.

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3) {
        printf("USAGE: ./s2html <source_file.c> [output_file.html]\n");
        return 1;
    }

    const char *src_filename = argv[1];
    char dest_filename[256];

    //Use custom output name if provided, else append .html 
    if (argc == 3) {
        strncpy(dest_filename, argv[2], sizeof(dest_filename) - 1);
        dest_filename[sizeof(dest_filename) - 1] = '\0';
    } else {
        snprintf(dest_filename, sizeof(dest_filename), "%s.html", src_filename);
    }

    FILE *src_fp = fopen(src_filename, "r");
    if (src_fp == NULL) {
        perror("Error opening source file");
        return 1;
    }

    FILE *dest_fp = fopen(dest_filename, "w");
    if (dest_fp == NULL) {
        perror("Error creating HTML file");
        fclose(src_fp);
        return 1;
    }

    printf("Converting '%s' -> '%s'...\n", src_filename, dest_filename);

    write_html_header(dest_fp, src_filename);
    convert_source_to_html(src_fp, dest_fp);
    write_html_footer(dest_fp);

    fclose(src_fp);
    fclose(dest_fp);

    printf("Success! Generated '%s'. Open it in any browser to view.\n", dest_filename);
    return 0;
}

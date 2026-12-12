#ifndef S2HTML_H
#define S2HTML_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LEN 1024

/* Token Categories for Syntax Highlighting */
typedef enum {
    TOK_PREPROCESSOR,
    TOK_COMMENT,
    TOK_KEYWORD_TYPE,
    TOK_KEYWORD_CONTROL,
    TOK_STRING,
    TOK_CHAR,
    TOK_NUMBER,
    TOK_OPERATOR,
    TOK_IDENTIFIER,
    TOK_SPECIAL,
    TOK_WHITESPACE,
    TOK_EOF
} TokenCategory;

/* Function Prototypes */
void write_html_header(FILE *dest_fp, const char *title);
void write_html_footer(FILE *dest_fp);
void write_escaped_html(FILE *dest_fp, const char *str);
int is_type_keyword(const char *str);
int is_control_keyword(const char *str);
void convert_source_to_html(FILE *src_fp, FILE *dest_fp);

#endif

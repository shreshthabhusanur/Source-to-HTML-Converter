#include "s2html.h"

//executing method
//gcc main.c s2html.c -o s2html
//./s2html main.c
//open main.c.html

//Data Type & Storage Class Keywords
static const char *type_keywords[] = {
    "auto", "char", "const", "double", "enum", "extern", "float", "int",
    "long", "register", "short", "signed", "static", "struct", "typedef",
    "union", "unsigned", "void", "volatile"
};

//Control Flow & Other C Keywords
static const char *control_keywords[] = {
    "break", "case", "continue", "default", "do", "else", "for", "goto",
    "if", "return", "sizeof", "switch", "while"
};

#define NUM_TYPE_KW (sizeof(type_keywords) / sizeof(type_keywords[0]))
#define NUM_CTRL_KW (sizeof(control_keywords) / sizeof(control_keywords[0]))

int is_type_keyword(const char *str) {
    for (size_t i = 0; i < NUM_TYPE_KW; i++) {
        if (strcmp(str, type_keywords[i]) == 0) return 1;
    }
    return 0;
}

int is_control_keyword(const char *str) {
    for (size_t i = 0; i < NUM_CTRL_KW; i++) {
        if (strcmp(str, control_keywords[i]) == 0) return 1;
    }
    return 0;
}

//Escape HTML-reserved characters (<, >, &) so C code renders safely
void write_escaped_html(FILE *dest_fp, const char *str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        switch (str[i]) {
            case '<':  fprintf(dest_fp, "&lt;"); break;
            case '>':  fprintf(dest_fp, "&gt;"); break;
            case '&':  fprintf(dest_fp, "&amp;"); break;
            case '"':  fprintf(dest_fp, "&quot;"); break;
            default:   fputc(str[i], dest_fp); break;
        }
    }
}

//Write HTML5 Document Header with Dark Theme Syntax Highlighting CSS
void write_html_header(FILE *dest_fp, const char *title) {
    fprintf(dest_fp, "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n");
    fprintf(dest_fp, "<meta charset=\"UTF-8\">\n");
    fprintf(dest_fp, "<title>%s - Syntax Highlighted</title>\n", title);
    fprintf(dest_fp, "<style>\n");
    fprintf(dest_fp, "  body { background-color: #1e1e1e; color: #d4d4d4; font-family: 'Consolas', 'Courier New', monospace; padding: 20px; }\n");
    fprintf(dest_fp, "  h2 { color: #569cd6; border-bottom: 1px solid #333; padding-bottom: 8px; }\n");
    fprintf(dest_fp, "  pre { background-color: #252526; padding: 16px; border-radius: 6px; overflow-x: auto; line-height: 1.5; font-size: 14px; }\n");
    fprintf(dest_fp, "  .preprocess { color: #c586c0; font-weight: bold; }\n");
    fprintf(dest_fp, "  .comment    { color: #6a9955; font-style: italic; }\n");
    fprintf(dest_fp, "  .kw_type    { color: #569cd6; font-weight: bold; }\n");
    fprintf(dest_fp, "  .kw_ctrl    { color: #c586c0; font-weight: bold; }\n");
    fprintf(dest_fp, "  .string     { color: #ce9178; }\n");
    fprintf(dest_fp, "  .char_lit   { color: #ce9178; }\n");
    fprintf(dest_fp, "  .number     { color: #b5cea8; }\n");
    fprintf(dest_fp, "  .operator   { color: #d4d4d4; }\n");
    fprintf(dest_fp, "  .identifier { color: #9cdcfe; }\n");
    fprintf(dest_fp, "  .special    { color: #ffd700; }\n");
    fprintf(dest_fp, "</style>\n</head>\n<body>\n");
    fprintf(dest_fp, "<h2>Source File: %s</h2>\n<pre>\n", title);
}

//Write HTML Closing Tags
void write_html_footer(FILE *dest_fp) {
    fprintf(dest_fp, "\n</pre>\n</body>\n</html>\n");
}

//Helper to wrap a token in an HTML <span> with its CSS class
static void write_styled_token(FILE *dest_fp, const char *css_class, const char *lexeme) {
    fprintf(dest_fp, "<span class=\"%s\">", css_class);
    write_escaped_html(dest_fp, lexeme);
    fprintf(dest_fp, "</span>");
}

//Main Conversion Engine: Scans C Source and Emits Styled HTML
void convert_source_to_html(FILE *src_fp, FILE *dest_fp) {
    int ch;
    char buf[MAX_TOKEN_LEN];

    while ((ch = fgetc(src_fp)) != EOF) {
        // 1. Preserve Whitespace & Newlines Exactly
        if (isspace(ch)) {
            fputc(ch, dest_fp);
            continue;
        }

        // 2. Preprocessor Directives (#include, #define, etc.)
        if (ch == '#') {
            int i = 0;
            buf[i++] = (char)ch;
            while ((ch = fgetc(src_fp)) != EOF && ch != '\n') {
                if (i < MAX_TOKEN_LEN - 1) buf[i++] = (char)ch;
            }
            buf[i] = '\0';
            write_styled_token(dest_fp, "preprocess", buf);
            if (ch == '\n') fputc('\n', dest_fp);
            continue;
        }

        // 3. Comments (Single-line and Multi-line) vs Division Operator
        if (ch == '/') {
            int next = fgetc(src_fp);
            if (next == '/') {
                int i = 0;
                buf[i++] = '/';
                buf[i++] = '/';
                while ((ch = fgetc(src_fp)) != EOF && ch != '\n') {
                    if (i < MAX_TOKEN_LEN - 1) buf[i++] = (char)ch;
                }
                buf[i] = '\0';
                write_styled_token(dest_fp, "comment", buf);
                if (ch == '\n') fputc('\n', dest_fp);
                continue;
            } else if (next == '*') {
                fprintf(dest_fp, "<span class=\"comment\">/*");
                int prev = 0;
                while ((ch = fgetc(src_fp)) != EOF) {
                    if (prev == '*' && ch == '/') {
                        fputc('/', dest_fp);
                        break;
                    }
                    char tmp[2] = {(char)ch, '\0'};
                    write_escaped_html(dest_fp, tmp);
                    prev = ch;
                }
                fprintf(dest_fp, "</span>");
                continue;
            } else {
                if (next != EOF) ungetc(next, src_fp);
            }
        }

        // 4. Identifiers & Keywords
        if (isalpha(ch) || ch == '_') {
            int i = 0;
            buf[i++] = (char)ch;
            while ((ch = fgetc(src_fp)) != EOF && (isalnum(ch) || ch == '_')) {
                if (i < MAX_TOKEN_LEN - 1) buf[i++] = (char)ch;
            }
            if (ch != EOF) ungetc(ch, src_fp);
            buf[i] = '\0';

            if (is_type_keyword(buf)) {
                write_styled_token(dest_fp, "kw_type", buf);
            } else if (is_control_keyword(buf)) {
                write_styled_token(dest_fp, "kw_ctrl", buf);
            } else {
                write_styled_token(dest_fp, "identifier", buf);
            }
            continue;
        }

        // 5. Numeric Constants
        if (isdigit(ch)) {
            int i = 0;
            buf[i++] = (char)ch;
            while ((ch = fgetc(src_fp)) != EOF && (isalnum(ch) || ch == '.')) {
                if (i < MAX_TOKEN_LEN - 1) buf[i++] = (char)ch;
            }
            if (ch != EOF) ungetc(ch, src_fp);
            buf[i] = '\0';
            write_styled_token(dest_fp, "number", buf);
            continue;
        }

        // 6. String Literals
        if (ch == '"') {
            int i = 0;
            buf[i++] = '"';
            while ((ch = fgetc(src_fp)) != EOF && ch != '"') {
                if (ch == '\\') {
                    if (i < MAX_TOKEN_LEN - 1) buf[i++] = '\\';
                    ch = fgetc(src_fp);
                    if (ch == EOF) break;
                }
                if (i < MAX_TOKEN_LEN - 1) buf[i++] = (char)ch;
            }
            if (ch == '"' && i < MAX_TOKEN_LEN - 1) buf[i++] = '"';
            buf[i] = '\0';
            write_styled_token(dest_fp, "string", buf);
            continue;
        }

        // 7. Character Constants
        if (ch == '\'') {
            int i = 0;
            buf[i++] = '\'';
            while ((ch = fgetc(src_fp)) != EOF && ch != '\'') {
                if (ch == '\\') {
                    if (i < MAX_TOKEN_LEN - 1) buf[i++] = '\\';
                    ch = fgetc(src_fp);
                    if (ch == EOF) break;
                }
                if (i < MAX_TOKEN_LEN - 1) buf[i++] = (char)ch;
            }
            if (ch == '\'' && i < MAX_TOKEN_LEN - 1) buf[i++] = '\'';
            buf[i] = '\0';
            write_styled_token(dest_fp, "char_lit", buf);
            continue;
        }

        // 8. Special Delimiters vs Operators
        buf[0] = (char)ch;
        buf[1] = '\0';
        if (strchr("(){}[];,.", ch) != NULL) {
            write_styled_token(dest_fp, "special", buf);
        } else {
            write_styled_token(dest_fp, "operator", buf);
        }
    }
}

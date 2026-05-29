#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CLEAR "clear"
#define MAX_SIZE_OF_LINES 100
#define MAX_LINE_SIZE 256

char lines[MAX_SIZE_OF_LINES][MAX_LINE_SIZE];
int line_counter = 1;

void cmd_append() {
    printf("Enter text to append: ");
    char bufer_f_text[MAX_LINE_SIZE];
    fgets(bufer_f_text, MAX_LINE_SIZE, stdin);

    int lent = strlen(bufer_f_text);
    if (lent > 0 && bufer_f_text[lent - 1] == '\n') {
        bufer_f_text[lent - 1] = '\0';
    }

    int cur_lent = strlen(lines[line_counter - 1]);
    if (cur_lent + strlen(bufer_f_text) >= MAX_LINE_SIZE) {
        printf("Error line is tooooo long\n");
        return;
    }

    strcat(lines[line_counter - 1], bufer_f_text);
    printf("text appended\n");
}

void cmd_newline() {
    if (line_counter >= MAX_SIZE_OF_LINES) {
        printf("Error: too many lines\n");
        return;
    }
    lines[line_counter][0] = '\0';
    line_counter++;
    printf("new line started\n");
}

void cmd_save() {
    char filename[256];
    printf("enter the file name for saving ");
    fgets(filename, 256, stdin);

    int len = strlen(filename);
    if (filename[len - 1] == '\n') {
        filename[len - 1] = '\0';
    }

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("error not open file\n");
        return;
    }

    for (int i = 0; i < line_counter; i++) {
        fprintf(f, "%s", lines[i]);
        if (i < line_counter - 1) {
            fprintf(f, "\n");
        }
    }

    fclose(f);
    printf("text s been saved good\n");
}

void cmd_load() {
    char filename[256];
    printf("enter the file for loading: ");
    fgets(filename, 256, stdin);

    int len = strlen(filename);
    if (filename[len - 1] == '\n') {
        filename[len - 1] = '\0';
    }

    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("error: file not found\n");
        return;
    }

    line_counter = 0;
    for (int i = 0; i < MAX_SIZE_OF_LINES; i++) {
        lines[i][0] = '\0';
    }

    while (line_counter < MAX_SIZE_OF_LINES) {
        if (fgets(lines[line_counter], MAX_LINE_SIZE, f) == NULL) {
            break;
        }
        int l = strlen(lines[line_counter]);
        if (lines[line_counter][l - 1] == '\n') {
            lines[line_counter][l - 1] = '\0';
        }
        line_counter++;
    }

    if (line_counter == 0) {
        line_counter = 1;
    }

    fclose(f);
    printf("text s been loaded good \n");
}

void cmd_print() {
    if (line_counter == 1 && strlen(lines[0]) == 0) {
        printf("(empty buffer)\n");
        return;
    }
    for (int i = 0; i < line_counter; i++) {
        printf("%s\n", lines[i]);
    }
}

void cmd_insert() {
    int l_index, col_idx;
    printf("Choose line and index: ");
    scanf("%d %d", &l_index, &col_idx);
    while (getchar() != '\n');

    if (l_index < 0 || l_index >= line_counter) {
        printf("er wrong line number\n");
        return;
    }

    int cur_len = strlen(lines[l_index]);
    if (col_idx < 0 || col_idx > cur_len) {
        printf("er wrong column number\n");
        return;
    }

    char buf[MAX_LINE_SIZE];
    printf("enter text to insert: ");
    fgets(buf, MAX_LINE_SIZE, stdin);

    int blen = strlen(buf);
    if (buf[blen - 1] == '\n') {
        buf[blen - 1] = '\0';
        blen--;
    }

    if (cur_len + blen >= MAX_LINE_SIZE) {
        printf("Er: text too long\n");
        return;
    }

    memmove(lines[l_index] + col_idx + blen,
            lines[l_index] + col_idx,
            cur_len - col_idx + 1);

    memcpy(lines[l_index] + col_idx, buf, blen);

    printf("Text inserted\n");
}

void cmd_search() {
    char pattern[MAX_LINE_SIZE];
    printf("enter text to search: ");
    fgets(pattern, MAX_LINE_SIZE, stdin);

    int plen = strlen(pattern);
    if (pattern[plen - 1] == '\n') {
        pattern[plen - 1] = '\0';
        plen--;
    }

    if (plen == 0) {
        printf("Empty pattern\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < line_counter; i++) {
        char *p = lines[i];
        while ((p = strstr(p, pattern)) != NULL) {
            int col = p - lines[i];
            printf("text s present in this position %d %d\n", i, col);
            found++;
            p += plen;
        }
    }

    if (found == 0) {
        printf("Pattern not found \n");
    }
}

void cmd_clear() {
    system(CLEAR);
}

void print_menu() {
    printf("\n===== Simple Text Editor =====\n");
    printf("1 - Append text to end\n");
    printf("2 - New line\n");
    printf("3 - Save to file\n");
    printf("4 - Load from file\n");
    printf("5 - Print text\n");
    printf("6 - Insert text (line col)\n");
    printf("7 - Search\n");
    printf("8 - Clear console\n");
    printf("0 - Exit\n");
    printf("==============================\n");
    printf("Choose the command: ");
}

int main() {
    lines[0][0] = '\0';

    int cmd;

    while (1) {
        print_menu();
        scanf("%d", &cmd);
        while (getchar() != '\n');

        if (cmd == 1) {
            cmd_append();
        } else if (cmd == 2) {
            cmd_newline();
        } else if (cmd == 3) {
            cmd_save();
        } else if (cmd == 4) {
            cmd_load();
        } else if (cmd == 5) {
            cmd_print();
        } else if (cmd == 6) {
            cmd_insert();
        } else if (cmd == 7) {
            cmd_search();
        } else if (cmd == 8) {
            cmd_clear();
        } else if (cmd == 0) {
            printf("Goodbye!\n");
            return 0;
        } else {
            printf("The command s not implemented \n");
        }
    }

    return 0;
}
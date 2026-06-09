#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CLEAR "clear"
#define MAX_SIZE_OF_LINES 100
#define MAX_LINE_SIZE 256

char lines[MAX_SIZE_OF_LINES][MAX_LINE_SIZE];
int line_counter = 1;

char clipboard[MAX_LINE_SIZE];

char und_buf[10][MAX_SIZE_OF_LINES][MAX_LINE_SIZE];
int und_lc[10];
int und_top = 0;
char re_buf[10][MAX_SIZE_OF_LINES][MAX_LINE_SIZE];
int re_lc[10];
int re_top = 0;

void save_undo() {
    if (und_top == 10) {
        for (int i = 0; i < 9; i++) { memcpy(und_buf[i], und_buf[i+1], sizeof(und_buf[0])); und_lc[i] = und_lc[i+1]; }
        und_top--;
    }
    memcpy(und_buf[und_top], lines, sizeof(lines));
    und_lc[und_top] = line_counter;
    und_top++;
    re_top = 0;
}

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

    save_undo();
    strcat(lines[line_counter - 1], bufer_f_text);
    printf("text appended\n");
}

void cmd_newline() {
    if (line_counter >= MAX_SIZE_OF_LINES) {
        printf("Error: too many lines\n");
        return;
    }
    save_undo();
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

    save_undo();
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

void cmd_delete() {
    int l, col, count;
    printf("Choose line, index and number of symbols: ");
    scanf("%d %d %d", &l, &col, &count);
    while (getchar() != '\n');
    if (l < 0 || l >= line_counter) { printf("wrong line\n"); return; }
    int len = strlen(lines[l]);
    if (col < 0 || col >= len) { printf("wrong col\n"); return; }
    if (col + count > len) count = len - col;
    save_undo();
    memmove(lines[l] + col, lines[l] + col + count, len - col - count + 1);
    printf("deleted\n");
}

void cmd_undo() {
    if (und_top == 0) { printf("nothing to undo\n"); return; }
    if (re_top == 10) re_top--;
    memcpy(re_buf[re_top], lines, sizeof(lines));
    re_lc[re_top] = line_counter;
    re_top++;
    und_top--;
    memcpy(lines, und_buf[und_top], sizeof(lines));
    line_counter = und_lc[und_top];
    printf("undo done\n");
}

void cmd_redo() {
    if (re_top == 0) { printf("nothing to redo\n"); return; }
    memcpy(und_buf[und_top], lines, sizeof(lines));
    und_lc[und_top] = line_counter;
    und_top++;
    re_top--;
    memcpy(lines, re_buf[re_top], sizeof(lines));
    line_counter = re_lc[re_top];
    printf("redo done\n");
}

void cmd_cut() {
    int l, col, count;
    printf("Choose line and index and number of symbols: ");
    scanf("%d %d %d", &l, &col, &count);
    while (getchar() != '\n');
    if (l < 0 || l >= line_counter) { printf("wrong line\n"); return; }
    int len = strlen(lines[l]);
    if (col < 0 || col >= len) { printf("wrong col\n"); return; }
    if (col + count > len) count = len - col;
    strncpy(clipboard, lines[l] + col, count);
    clipboard[count] = '\0';
    save_undo();
    memmove(lines[l] + col, lines[l] + col + count, len - col - count + 1);
    printf("cut done\n");
}

void cmd_paste() {
    int l, col;
    printf("Choose line and index: ");
    scanf("%d %d", &l, &col);
    while (getchar() != '\n');
    if (strlen(clipboard) == 0) { printf("clipboard empty\n"); return; }
    if (l < 0 || l >= line_counter) { printf("wrong line\n"); return; }
    int len = strlen(lines[l]);
    int clen = strlen(clipboard);
    if (col < 0 || col > len) { printf("wrong col\n"); return; }
    if (len + clen >= MAX_LINE_SIZE) { printf("too long\n"); return; }
    save_undo();
    memmove(lines[l] + col + clen, lines[l] + col, len - col + 1);
    memcpy(lines[l] + col, clipboard, clen);
    printf("pasted\n");
}

void cmd_copy() {
    int l, col, count;
    printf("Choose line and index and number of symbols: ");
    scanf("%d %d %d", &l, &col, &count);
    while (getchar() != '\n');
    if (l < 0 || l >= line_counter) { printf("wrong line\n"); return; }
    int len = strlen(lines[l]);
    if (col < 0 || col >= len) { printf("wrong col\n"); return; }
    if (col + count > len) count = len - col;
    strncpy(clipboard, lines[l] + col, count);
    clipboard[count] = '\0';
    printf("copied\n");
}

void cmd_insert_replace() {
    int l, col;
    printf("Choose line and index: ");
    scanf("%d %d", &l, &col);
    while (getchar() != '\n');
    if (l < 0 || l >= line_counter) { printf("wrong line\n"); return; }
    int len = strlen(lines[l]);
    if (col < 0 || col > len) { printf("wrong col\n"); return; }
    char buf[MAX_LINE_SIZE];
    printf("Write text: ");
    fgets(buf, MAX_LINE_SIZE, stdin);
    int blen = strlen(buf);
    if (buf[blen-1] == '\n') buf[--blen] = '\0';
    if (col + blen >= MAX_LINE_SIZE) { printf("too long\n"); return; }
    save_undo();
    memcpy(lines[l] + col, buf, blen);
    if (col + blen > len) lines[l][col + blen] = '\0';
    printf("inserted with replacement\n");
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
    printf("8 - Delete\n");
    printf("9 - Undo\n");
    printf("10 - Redo\n");
    printf("11 - Cut\n");
    printf("12 - Paste\n");
    printf("13 - Copy\n");
    printf("14 - Insert with replacement\n");
    printf("15 - Clear console\n");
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
            cmd_delete();
        } else if (cmd == 9) {
            cmd_undo();
        } else if (cmd == 10) {
            cmd_redo();
        } else if (cmd == 11) {
            cmd_cut();
        } else if (cmd == 12) {
            cmd_paste();
        } else if (cmd == 13) {
            cmd_copy();
        } else if (cmd == 14) {
            cmd_insert_replace();
        } else if (cmd == 15) {
            cmd_clear();
        } else if (cmd == 0) {
            printf("Bye bye bye\n");
            return 0;
        } else {
            printf("The command s nt implemented \n");
        }
    }

    return 0;
}
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Put all 32 standard C keywords in an array
const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"
};

int main() {
    FILE *file = fopen("program.txt", "r");
    if (!file) return printf("Error opening file.\n"), 1;

    printf("+-----+-----------------+----------------+\n");
    printf("|  #  | Category        | Lexeme         |\n");
    printf("+-----+-----------------+----------------+\n");

    int ch, count = 1, i = 0;
    char buffer[100];

    while ((ch = fgetc(file)) != EOF) {
        if (isspace(ch)) continue;

        // 1. Words / Keywords / Identifiers
        if (isalpha(ch) || ch == '_') {
            i = 0;
            while (isalnum(ch) || ch == '_') {
                buffer[i++] = ch;
                ch = fgetc(file);
            }
            buffer[i] = '\0';
            ungetc(ch, file); 

            // Loop through the array to check for a keyword match
            int is_keyword = 0;
            for (size_t k = 0; k < sizeof(keywords) / sizeof(keywords[0]); k++) {
                if (strcmp(buffer, keywords[k]) == 0) {
                    is_keyword = 1;
                    break;
                }
            }

            if (is_keyword)
                printf("| %-3d | Keyword         | %-14s |\n", count++, buffer);
            else
                printf("| %-3d | Identifier      | %-14s |\n", count++, buffer);
        }
        // 2. Numeric Literals
        else if (isdigit(ch)) {
            i = 0;
            while (isdigit(ch)) {
                buffer[i++] = ch;
                ch = fgetc(file);
            }
            buffer[i] = '\0';
            ungetc(ch, file);
            printf("| %-3d | Numeric Literal | %-14s |\n", count++, buffer);
        }
        // 3. String Literals
        else if (ch == '"') {
            i = 0;
            while ((ch = fgetc(file)) != '"' && ch != EOF) {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';
            printf("| %-3d | String Literal  | %-14s |\n", count++, buffer);
        }
        // 4. Character Literals
        else if (ch == '\'') {
            i = 0;
            while ((ch = fgetc(file)) != '\'' && ch != EOF) {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';
            printf("| %-3d | Char Literal    | %-14s |\n", count++, buffer);
        }
        // 5. Mathematical Operators
        else if (strchr("+*-/=><!", ch)) {
            printf("| %-3d | Operator        | %-14c |\n", count++, ch);
        }
        // 6. Brackets, semicolons, commas
        else if (ispunct(ch)) {
            printf("| %-3d | Punctuation     | %-14c |\n", count++, ch);
        }
    }

    printf("+-----+-----------------+----------------+\n");
    fclose(file);
    return 0;
}






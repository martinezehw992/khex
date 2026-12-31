#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define BYTES_PER_LINE 16

static void print_hex_dump(FILE *fp) {
    unsigned char buffer[BYTES_PER_LINE];
    size_t offset = 0;
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, BYTES_PER_LINE, fp)) > 0) {
        printf("%08zx  ", offset);

        for (size_t i = 0; i < BYTES_PER_LINE; i++) {
            if (i < bytes_read) {
                printf("%02x ", buffer[i]);
            } else {
                printf("   ");
            }
            if (i == 7) {
                printf(" ");
            }
        }

        printf(" |");
        for (size_t i = 0; i < bytes_read; i++) {
            printf("%c", isprint(buffer[i]) ? buffer[i] : '.');
        }
        printf("|\n");

        offset += bytes_read;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    print_hex_dump(fp);
    fclose(fp);
    return EXIT_SUCCESS;
}

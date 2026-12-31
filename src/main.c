#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KHEX_VERSION "1.0.0"
#define BYTES_PER_LINE 16

static void print_usage(const char *prog) {
    fprintf(stderr,
            "Usage: %s [options] <file>\n"
            "Options:\n"
            "  -s <offset>   Start reading at byte offset (decimal or 0x hex)\n"
            "  -n <length>   Read at most <length> bytes\n"
            "  -v, --version Show version information\n"
            "  -h, --help    Show this help message\n",
            prog);
}

static int parse_size(const char *str, size_t *out) {
    char *end = NULL;
    errno = 0;
    unsigned long long val = strtoull(str, &end, 0);
    if (errno != 0 || end == str || *end != '\0') {
        return -1;
    }
    *out = (size_t)val;
    return 0;
}

static void print_hex_dump(FILE *fp, size_t start_offset, int has_limit, size_t limit) {
    unsigned char buffer[BYTES_PER_LINE];
    size_t offset = start_offset;
    size_t total_read = 0;

    while (1) {
        size_t to_read = BYTES_PER_LINE;
        if (has_limit) {
            if (total_read >= limit) {
                break;
            }
            if (limit - total_read < to_read) {
                to_read = limit - total_read;
            }
        }

        size_t bytes_read = fread(buffer, 1, to_read, fp);
        if (bytes_read == 0) {
            break;
        }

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
        total_read += bytes_read;
    }
}

int main(int argc, char *argv[]) {
    size_t offset = 0;
    size_t limit = 0;
    int has_limit = 0;
    const char *filepath = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return EXIT_SUCCESS;
        }
        if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            printf("khex %s\n", KHEX_VERSION);
            return EXIT_SUCCESS;
        }
        if (strcmp(argv[i], "-s") == 0) {
            if (i + 1 >= argc || parse_size(argv[++i], &offset) != 0) {
                fprintf(stderr, "Error: invalid value for -s\n");
                return EXIT_FAILURE;
            }
            continue;
        }
        if (strcmp(argv[i], "-n") == 0) {
            if (i + 1 >= argc || parse_size(argv[++i], &limit) != 0) {
                fprintf(stderr, "Error: invalid value for -n\n");
                return EXIT_FAILURE;
            }
            has_limit = 1;
            continue;
        }
        if (argv[i][0] == '-') {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
        if (filepath != NULL) {
            fprintf(stderr, "Error: multiple input files specified\n");
            return EXIT_FAILURE;
        }
        filepath = argv[i];
    }

    if (!filepath) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(filepath, "rb");
    if (!fp) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    if (offset > 0 && fseek(fp, (long)offset, SEEK_SET) != 0) {
        perror("Error seeking file");
        fclose(fp);
        return EXIT_FAILURE;
    }

    print_hex_dump(fp, offset, has_limit, limit);
    fclose(fp);
    return EXIT_SUCCESS;
}

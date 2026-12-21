// Read Krama source file and dump to stdout

#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "exit_codes.h"

static const char *usage_msg = "Usage:\n"
                               "    kramac file\n"
                               "    kramac --dump-exit-codes";

int main(int argc, char *argv[])
{
        int exit_status = KRAMA_ERR(UNKNOWN);

        if (argc != 2) {
                fprintf(stderr, "%s\n%s\n",
                        ((argc < 2) ? "No file provided" : "Too many arguments"), usage_msg);
                exit(KRAMA_ERR(USAGE));
        }
        if (!strcmp(argv[1], "--dump-exit-codes")) {
                exit_codes_dump();
        }
        if (!strcmp(argv[1], "--") || !strcmp(argv[1], "-")) {
                fprintf(stderr, "%s is reserved; not recognized as an option or a file\n%s\n",
                        argv[1], usage_msg);
                exit(KRAMA_ERR(USAGE));
        }
        if (argv[1][0] == '-') {
                fprintf(stderr, "Invalid option: %s\nIf it's a file use './%s'\n%s\n", argv[1],
                        argv[1], usage_msg);
                exit(KRAMA_ERR(USAGE));
        }

        const char *path = argv[1];

        FILE *fp = fopen(path, "rb");
        if (!fp) {
                fprintf(stderr, "Unable to open file!\n%s\n", strerror(errno));
                return KRAMA_ERR(INPUT);
        }

        struct stat stat_buf;
        if (fstat(fileno(fp), &stat_buf)) {
                fprintf(stderr, "Unable to stat file: %s\n", strerror(errno));
                exit_status = KRAMA_ERR(ENV);
                goto cleanup_file;
        }
        if (!S_ISREG(stat_buf.st_mode)) {
                fprintf(stderr, "Not a regular file: %s\n", path);
                exit_status = KRAMA_ERR(INPUT);
                goto cleanup_file;
        }

        static_assert(sizeof(off_t) <= sizeof(size_t), "Unsafe to cast st_size to size_t");

        // File is regular, st_size is its count of bytes, width checked by
        // static_assert above
        size_t file_sz = (size_t)stat_buf.st_size;
        char *buf = malloc(file_sz + 1);
        if (!buf) {
                fprintf(stderr, "Allocation failed. Unable to alloc %zu bytes\n", file_sz);
                exit_status = KRAMA_ERR(OOM);
                goto cleanup_file;
        }
        buf[file_sz] = '\0';

        size_t read_sz = fread(buf, 1, file_sz, fp);
        if (read_sz < file_sz) {
                if (ferror(fp)) {
                        fprintf(stderr, "Error occurred while reading file!\n%s\n",
                                strerror(errno));
                        exit_status = KRAMA_ERR(ENV);
                } else if (feof(fp)) {
                        fprintf(stderr, "Unexpected EOF encountered!\nExpected %zu bytes got %zu\n",
                                file_sz, read_sz);
                        exit_status = KRAMA_ERR(ENV);
                }
                goto cleanup_alloc;
        }
        printf("%s\n", buf);
        exit_status = KRAMA_SUCCESS;

cleanup_alloc:
        free(buf);

cleanup_file:
        fclose(fp);
        return exit_status;
}

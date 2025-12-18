#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <libgen.h>
#include <string.h>
#include <ctype.h>

#include "wc.h"

int read_file(char* path, char** read_string) {
    int fd = open(path, O_RDONLY);
    if (fd == -1) { 
        return -1;
    }

    else {
        // calculate file size
        struct stat st;
        if (fstat(fd, &st) == -1) { 
            close(fd); return -1; 
        }
        off_t size = st.st_size;

        // handle empty file
        if (size == 0) { 
            *read_string = malloc(1);   // allocate memory for empty String
            if (!*read_string) {
                close(fd);
                return -1;              // error: memory could not be allocated 
            }

            (*read_string)[0] = '\0';   // String is empty, so only the end-byte
            close(fd);
            return 0;
        }        // file is empty

        // allocate storage for the file
        // +1 for '\0'
        char *buf = malloc(size + 1);
        if (!buf) { close(fd); return -1;}

        ssize_t total = 0;
        // while loop needed bc func read() is not guarenteed to read the whole file at once
        while (total < size) {
            ssize_t n = read(fd, buf + total, size - total);
            if (n < 0) { free(buf); close(fd); return -1;}      // error in reading the file
            if (n == 0) break;      // end of file 
            total += n;             // update number of read bytes
        }
        buf[total] = '\0';          // set Zerobyte at the end of the String
        *read_string = buf;         // allocate the pointer to the start of the file
        close(fd);                  
        return (int)total;
    }
}


int internal_wc(char* path, struct Res* result) {
    char *read_string   = NULL;
    ssize_t len         = read_file(path, &read_string);

    if (len == -1)      { return -1; }
    else if (len == 0)  {
        result->lines = 0;
        result->words = 0;
        result->bytes = 0;
        return 0; 
        } 

    else {
        size_t lines = 0, words = 0, bytes = len;  // counter
        int in_word = 0;    // indicator if a word is read at the moment 
        
        for (int i=0; i < len; i++) {
            char c = read_string[i];
            // count lines
            if (c == '\n') { lines++; }

            // count words
            if (isspace((unsigned char)c)) {    // isspace requires char to be unsigned, otherwise undefined behavior
                in_word = 0; 
            }
            else {
                if (!in_word) {
                    words++;
                    in_word = 1;
                }
            }
            
        }
        result->lines = lines;
        result->words = words;
        result->bytes = bytes;

        free(read_string);
        return 0;

    }


}

void prettify_wc(struct Res* result, const char* path){
    printf("%zu %zu %zu %s\n", result->lines, result->words, result->bytes, path);
}

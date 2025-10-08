#include <stdio.h>
#include <string.h>

#define MAX_SIZE 4096
#define LINE_SIZE 16

int hexdump(char *filename) {
    FILE *f = fopen(filename, "rb");
    unsigned char buffer[MAX_SIZE] = {0};
    unsigned char line_buffer[LINE_SIZE + 1] = {0};
    unsigned int bytes_read;
    
    if(f == NULL) return 1;
    
    while((bytes_read = fread(buffer, 1, MAX_SIZE, f)) > 0)
        for(int i = 0; i < bytes_read; i++) {
            printf("%02x ", buffer[i]);
            
            if(buffer[i] > 32 && buffer[i] != 127) line_buffer[i % LINE_SIZE] = buffer[i];
            else line_buffer[i % LINE_SIZE] = '.';

            if((i + 1) % LINE_SIZE != 0 && i != bytes_read - 1) continue;

            int chars_on_line = (i % LINE_SIZE) + 1;
            int padding = (LINE_SIZE - chars_on_line) * 3;
            printf("%*s\t%s\n", padding, "", line_buffer);
            memset(line_buffer, 0, LINE_SIZE + 1);
        }
    
    fclose(f);
    return 0;
}

int main(int argc, char *argv[]) {
    if(argc < 2) return 1;
    hexdump(argv[1]);
    return 0;
}

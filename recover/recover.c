#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define BLOCK 512

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    uint8_t buffer[BLOCK];
    FILE *img = NULL;
    int file_count = 0;
    char filename[8];

    while (fread(buffer, 1, BLOCK, card) == BLOCK)
    {
        // Check if start of JPEG
        int is_jpeg = buffer[0] == 0xff &&
                      buffer[1] == 0xd8 &&
                      buffer[2] == 0xff &&
                      (buffer[3] & 0xf0) == 0xe0;

        if (is_jpeg)
        {
            if (img != NULL)
                fclose(img);

            sprintf(filename, "%03i.jpg", file_count);
            img = fopen(filename, "w");
            file_count++;
        }

        if (img != NULL)
        {
            fwrite(buffer, 1, BLOCK, img);
        }
    }

    if (img != NULL)
        fclose(img);

    fclose(card);
    return 0;
}

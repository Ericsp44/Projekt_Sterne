#include "file_copy.h"

void writeFileToSHM(mshm* shared_memory, t_image* image)
{
    size_t colorSize = image->header->bfSize - image->header->bfOffBits;
    fseek(image->fptr, image->header->bfOffBits, SEEK_SET);
    size_t n = fread(shared_memory->data, 1, colorSize, image->fptr);
}

void writeSHMToFile(t_image* image, mshm* shared_memory, const char* filename)
{
    FILE* fptr = fopen(filename, "wb");
    if (fptr == NULL) {
        perror("fopen");
        return;
    }
    if (fwrite(image->header, 1, sizeof(*image->header), fptr) != sizeof(*image->header))
        perror("fwrite header");
    if (fwrite(image->info_header, 1, sizeof(*image->info_header), fptr) != sizeof(*image->info_header))
        perror("fwrite info_header");
    if (fwrite(shared_memory->data, 1, shared_memory->size, fptr) != shared_memory->size)
        perror("fwrite data");

    fclose(fptr);
}


void writeImageHeader(t_image* image)
{
    long offset = 0;

    fseek(image->fptr, offset, SEEK_SET);
    fread(image->header, sizeof(*image->header), 1, image->fptr);
    offset += sizeof(*image->header);

    fseek(image->fptr, offset, SEEK_SET);
    fread(image->info_header, sizeof(*image->info_header), 1, image->fptr);
}


void printHeaderInfo(t_image* image)
{
    printf("BITMAPFILEHEADER\n");
    printf("Offset: 0x00 Byte: 2 bfType : 0x%x\n", image->header->bfType);
    printf("Offset: 0x02 Byte: 4 bfSize : 0x%x\n", image->header->bfSize);
    printf("Offset: 0x06 Byte: 2 bfReserved1 : 0x%x\n", image->header->bfReserved1);
    printf("Offset: 0x08 Byte: 2 bfReserved2 : 0x%x\n", image->header->bfReserved2);
    printf("Offset: 0x0A Byte: 4 bfOffBits : 0x%x\n", image->header->bfOffBits);

    printf("BITMAPINFOHEADER\n");
    printf("Offset: 0x0E Byte: 4 biSize : 0x%x\n", image->info_header->biSize);
    printf("Offset: 0x12 Byte: 4 biWidth : 0x%x (%d)\n", image->info_header->biWidth, image->info_header->biWidth);
    printf("Offset: 0x16 Byte: 4 biHeight : 0x%x (%d)\n", image->info_header->biHeight, image->info_header->biHeight);
    printf("Offset: 0x1A Byte: 2 biPlanes : 0x%x\n", image->info_header->biPlanes);
    printf("Offset: 0x1C Byte: 2 biBitCount : 0x%x\n", image->info_header->biBitCount);
    printf("Offset: 0x1E Byte: 4 biCompression : 0x%x\n", image->info_header->biCompression);
    printf("Offset: 0x22 Byte: 4 biSizeImage : 0x%x\n", image->info_header->biSizeImage);
    printf("Offset: 0x26 Byte: 4 biXPelsPerMeter : 0x%x\n", image->info_header->biXPelsPerMeter);
    printf("Offset: 0x2A Byte: 4 biYPelsPerMeter : 0x%x\n", image->info_header->biYPelsPerMeter);
    printf("Offset: 0x2E Byte: 4 biClrUsed : 0x%x\n", image->info_header->biClrUsed);
    printf("Offset: 0x32 Byte: 4 biClrImportant : 0x%x\n", image->info_header->biClrImportant);
}


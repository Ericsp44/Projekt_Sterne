#include "file_copy.h"

void file_to_shm(const char* file, mshm* shared_memory)
{
    FILE* fptr;
    fptr = fopen(file, "rb");
    if (fptr == NULL) {
        perror("File could not open for file size");
    }

    u_int32_t pixel_offset;
    fseek(fptr, 10, SEEK_SET);
    fread(&pixel_offset, sizeof(pixel_offset), 1, fptr);
    printf("Pixel Offset: %d\n", pixel_offset);

    
    u_int16_t biBitCount;
    
    fseek(fptr, 28, SEEK_SET);
    fread(&biBitCount, sizeof(biBitCount), 1, fptr);
    printf("biBitCount: %d\n", biBitCount);
    
    u_int8_t rgb[3];
    for(int i = 0; i < 3; i++)
    {
        fseek(fptr, pixel_offset, SEEK_SET);
        fread(&rgb[i], sizeof(u_int8_t), 1, fptr);
        
    }

    printf("R: %d, G: %d, B: %d\n", rgb[0], rgb[1], rgb[2]);


    fclose(fptr);

}

int read_from_file(FILE* fptr, int offset, int bytes)
{
    int out;
    fseek(fptr, offset, SEEK_SET);
    fread(&out, bytes, 1, fptr);
    return out;
}

void file_to_struct(const char* filename, bmp_header* header, bmp_infoheader* info_header)
{
    int offset = 0;
    FILE* fptr;
    fptr = fopen(filename, "rb");
    if (fptr == NULL) {
        perror("file_struct error");
    }

    fseek(fptr, offset, SEEK_SET);
    fread(header, sizeof(*header), 1, fptr);
    offset += sizeof(*header);

    fseek(fptr, offset, SEEK_SET);
    fread(info_header, sizeof(*info_header), 1, fptr);

    fclose(fptr);
}

void printStructInfo(const bmp_header *header, const bmp_infoheader *info_header)
{
    printf("BITMAPFILEHEADER\n");
    printf("Offset: 0x00 Byte: 2 bfType : 0x%x\n", header->bfType);
    printf("Offset: 0x02 Byte: 4 bfSize : 0x%x\n", header->bfSize);
    printf("Offset: 0x06 Byte: 2 bfReserved1 : 0x%x\n", header->bfReserved1);
    printf("Offset: 0x08 Byte: 2 bfReserved2 : 0x%x\n", header->bfReserved2);
    printf("Offset: 0x0A Byte: 4 bfOffBits : 0x%x\n", header->bfOffBits);

    printf("BITMAPINFOHEADER\n");
    printf("Offset: 0x0E Byte: 4 biSize : 0x%x\n", info_header->biSize);
    printf("Offset: 0x12 Byte: 4 biWidth : 0x%x (%d)\n", info_header->biWidth, info_header->biWidth);
    printf("Offset: 0x16 Byte: 4 biHeight : 0x%x (%d)\n", info_header->biHeight, info_header->biHeight);
    printf("Offset: 0x1A Byte: 2 biPlanes : 0x%x\n", info_header->biPlanes);
    printf("Offset: 0x1C Byte: 2 biBitCount : 0x%x\n", info_header->biBitCount);
    printf("Offset: 0x1E Byte: 4 biCompression : 0x%x\n", info_header->biCompression);
    printf("Offset: 0x22 Byte: 4 biSizeImage : 0x%x\n", info_header->biSizeImage);
    printf("Offset: 0x26 Byte: 4 biXPelsPerMeter : 0x%x\n", info_header->biXPelsPerMeter);
    printf("Offset: 0x2A Byte: 4 biYPelsPerMeter : 0x%x\n", info_header->biYPelsPerMeter);
    printf("Offset: 0x2E Byte: 4 biClrUsed : 0x%x\n", info_header->biClrUsed);
    printf("Offset: 0x32 Byte: 4 biClrImportant : 0x%x\n", info_header->biClrImportant);
}


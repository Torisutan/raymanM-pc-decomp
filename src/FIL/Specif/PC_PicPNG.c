#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_MemFile.h"
#include "FIL/Specif/PC_Picture.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"
#include <stdio.h>
#include <string.h>

typedef struct png_struct_def png_struct;
typedef struct png_info_struct png_info;
extern void *png_get_io_ptr(png_struct *png_ptr);
extern png_struct *png_create_write_struct(char *user_png_ver, void *error_ptr, void *error_fn, void *warn_fn);
extern void png_set_write_fn(png_struct *png_ptr, void *io_ptr, void (*write_data_fn)(png_struct *, unsigned char *, size_t), void (*output_flush_fn)(png_struct *));
extern png_info *png_create_info_struct(png_struct *png_ptr);
extern void png_set_IHDR(png_struct *png_ptr, png_info *info_ptr, unsigned long width, unsigned long height, int bit_depth, int color_type, int interlace_type, int compression_type, int filter_type);
extern void png_write_info(png_struct *png_ptr, png_info *info_ptr);
extern unsigned long png_get_rowbytes(png_struct *png_ptr, png_info *info_ptr);
extern void png_write_image(png_struct *png_ptr, unsigned char **image);
extern void png_write_end(png_struct *png_ptr, png_info *info_ptr);
extern void png_destroy_write_struct(png_struct **png_ptr_ptr, png_info **info_ptr_ptr);
extern png_struct *png_create_read_struct(char *user_png_ver, void *error_ptr, void *error_fn, void *warn_fn);
extern void png_set_read_fn(png_struct *png_ptr, void *io_ptr, void (*read_data_fn)(png_struct *, unsigned char *, size_t));
extern int png_check_sig(unsigned char *sig, int num);
extern void png_set_sig_bytes(png_struct *png_ptr, int num_bytes);
extern void png_read_info(png_struct *png_ptr, png_info *info_ptr);
extern unsigned long png_get_IHDR(png_struct *png_ptr, png_info *info_ptr, unsigned long *width, unsigned long *height, int *bit_depth, int *color_type, int *interlace_type, int *compression_type, int *filter_type);
extern void png_set_strip_16(png_struct *png_ptr);
extern unsigned long png_get_valid(png_struct *png_ptr, png_info *info_ptr, unsigned long flag);
extern void png_set_expand(png_struct *png_ptr);
extern unsigned long png_get_gAMA(png_struct *png_ptr, png_info *info_ptr, double *file_gamma);
extern void png_set_gamma(png_struct *png_ptr, double screen_gamma, double default_file_gamma);
extern void png_read_update_info(png_struct *png_ptr, png_info *info_ptr);
extern unsigned char png_get_channels(png_struct *png_ptr, png_info *info_ptr);
extern void png_read_image(png_struct *png_ptr, unsigned char **image);
extern void png_read_end(png_struct *png_ptr, png_info *info_ptr);
extern void png_destroy_read_struct(png_struct **png_ptr_ptr, png_info **info_ptr_ptr, png_info **end_info_ptr_ptr);

typedef struct tdstUnknown0044BAB0_
{
    unsigned char sig[8];
    png_struct *png_ptr;
    png_info *info_ptr;
    unsigned long width;
    unsigned long height;
    unsigned int channels;
    unsigned long row_bytes;
    int bit_depth;
    int color_type;
    double gamma;
    unsigned char **row_pointers;
    unsigned char *image_data;
} tdstUnknown0044BAB0;

void FUN_0044BA60(png_struct *png_ptr, unsigned char *data, size_t length)
{
    FUN_0044DB30(data, 1, length, (FIL_tdstMemFile *)png_get_io_ptr(png_ptr));
}

void FUN_0044BA80(png_struct *png_ptr, unsigned char *data, size_t length)
{
    fwrite(data, 1, length, (FILE *)png_get_io_ptr(png_ptr));
}

void FUN_0044BAB0(char *p_szFileName, FIL_tdstGF *p_stGF)
{
    tdstUnknown0044BAB0 stPng;
    FILE *p_stFile;
    unsigned long i;

    FIL_fn_bValidatePath("", p_szFileName);
    p_stFile = fopen(p_szFileName, "wb");
    if (p_stFile)
    {
        FUN_0044AF00(p_stGF);
        stPng.png_ptr = png_create_write_struct("1.0.9", NULL, NULL, NULL);
        png_set_write_fn(stPng.png_ptr, p_stFile, FUN_0044BA80, NULL);
        stPng.info_ptr = png_create_info_struct(stPng.png_ptr);
        if (p_stGF->ucBytesPerPixel == 3)
            png_set_IHDR(stPng.png_ptr, stPng.info_ptr, p_stGF->lWidth, p_stGF->lHeight, 8, 2, 0, 0, 0);
        else if (p_stGF->ucBytesPerPixel == 4)
            png_set_IHDR(stPng.png_ptr, stPng.info_ptr, p_stGF->lWidth, p_stGF->lHeight, 8, 6, 0, 0, 0);
        png_write_info(stPng.png_ptr, stPng.info_ptr);
        stPng.image_data = p_stGF->p_ucBitMap;
        stPng.row_bytes = png_get_rowbytes(stPng.png_ptr, stPng.info_ptr);
        stPng.row_pointers = (unsigned char **)HMU_fn_p_vMalloc(p_stGF->lHeight * sizeof(unsigned char *), 1);
        for (i = 0; i < (unsigned long)p_stGF->lHeight; i++)
            stPng.row_pointers[i] = stPng.image_data + i * stPng.row_bytes;
        png_write_image(stPng.png_ptr, stPng.row_pointers);
        png_write_end(stPng.png_ptr, stPng.info_ptr);
        fclose(p_stFile);
        HMU_fn_vFree(&stPng.row_pointers, 1);
        png_destroy_write_struct(&stPng.png_ptr, &stPng.info_ptr);
        FUN_0044AF00(p_stGF);
    }
}

void FUN_0044BC10(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    char szFileName[260];
    tdstUnknown0044BAB0 stPng;
    FIL_tdstMemFile stFile;
    unsigned long i;

    if (p_szFileName)
    {
        if (p_szPath && *p_szPath)
            sprintf(szFileName, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szFileName, "%s", p_szFileName);
        FUN_0044DAD0(&stFile, szFileName, "rb", 0);
    }
    else
        FUN_0044DAD0(&stFile, p_szPath, "", 1);
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucUnknown4 = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->lWidth = 0;
    p_stGF->lHeight = 0;
    p_stGF->lUnknown10 = 0;
    if (stFile.p_vCurrent)
    {
        stPng.png_ptr = png_create_read_struct("1.0.9", NULL, NULL, NULL);
        png_set_read_fn(stPng.png_ptr, &stFile, FUN_0044BA60);
        stPng.info_ptr = png_create_info_struct(stPng.png_ptr);
        FUN_0044DB30(stPng.sig, 8, 1, &stFile);
        if (png_check_sig(stPng.sig, 8))
        {
            png_set_sig_bytes(stPng.png_ptr, 8);
            png_read_info(stPng.png_ptr, stPng.info_ptr);
            png_get_IHDR(stPng.png_ptr, stPng.info_ptr, &stPng.width, &stPng.height, &stPng.bit_depth, &stPng.color_type, NULL, NULL, NULL);
            if (stPng.bit_depth == 16)
                png_set_strip_16(stPng.png_ptr);
            if (stPng.color_type == 3 || stPng.bit_depth < 8 || png_get_valid(stPng.png_ptr, stPng.info_ptr, 0x10))
                png_set_expand(stPng.png_ptr);
            if (png_get_gAMA(stPng.png_ptr, stPng.info_ptr, &stPng.gamma))
                png_set_gamma(stPng.png_ptr, 2.2, stPng.gamma);
            png_read_update_info(stPng.png_ptr, stPng.info_ptr);
            png_get_IHDR(stPng.png_ptr, stPng.info_ptr, &stPng.width, &stPng.height, &stPng.bit_depth, &stPng.color_type, NULL, NULL, NULL);
            stPng.row_bytes = png_get_rowbytes(stPng.png_ptr, stPng.info_ptr);
            stPng.channels = png_get_channels(stPng.png_ptr, stPng.info_ptr);
            stPng.image_data = (unsigned char *)HMU_fn_p_vMalloc(stPng.row_bytes * stPng.height, 1);
            stPng.row_pointers = (unsigned char **)HMU_fn_p_vMalloc(stPng.height * sizeof(unsigned char *), 1);
            for (i = 0; i < stPng.height; i++)
                stPng.row_pointers[i] = stPng.image_data + i * stPng.row_bytes;
            png_read_image(stPng.png_ptr, stPng.row_pointers);
            png_read_end(stPng.png_ptr, NULL);
            HMU_fn_vFree(&stPng.row_pointers, 1);
            p_stGF->p_ucBitMap = stPng.image_data;
            p_stGF->ucBytesPerPixel = stPng.channels;
            p_stGF->lWidth = stPng.width;
            p_stGF->lHeight = stPng.height;
            if (stPng.channels == 3)
                p_stGF->lUnknown10 = 0x378;
            else if (stPng.channels == 4)
                p_stGF->lUnknown10 = 0x22B8;
            FUN_0044AF00(p_stGF);
        }
        png_destroy_read_struct(&stPng.png_ptr, &stPng.info_ptr, NULL);
        FUN_0044DB10(&stFile);
    }
}

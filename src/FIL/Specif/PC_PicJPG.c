#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_MemFile.h"
#include "FIL/Specif/PC_Picture.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"
#include <stdio.h>
#include <string.h>
#include <setjmp.h>

#define JCONFIG_INCLUDED
#define HAVE_PROTOTYPES
#define HAVE_UNSIGNED_CHAR
#define HAVE_UNSIGNED_SHORT
#define HAVE_STDDEF_H
#define HAVE_STDLIB_H
typedef unsigned char boolean;
#define HAVE_BOOLEAN
#pragma pack(push, 4)
#include <jpeglib.h>
#pragma pack(pop)

struct my_error_mgr
{
    struct jpeg_error_mgr pub;
    jmp_buf setjmp_buffer;
};

typedef struct tdstUnknown0044BF20_
{
    struct my_error_mgr jerr;
    struct jpeg_decompress_struct dinfo;
    struct jpeg_compress_struct cinfo;
    unsigned char *image_data;
} tdstUnknown0044BF20;

void FUN_0044BF20(char *p_szFileName, FIL_tdstGF *p_stGF)
{
    tdstUnknown0044BF20 stJpg;
    FIL_tdstMemFile stFile;
    JSAMPROW row_pointer[1];
    int row_stride;

    FIL_fn_bValidatePath("", p_szFileName);
    FUN_0044DAD0(&stFile, p_szFileName, "wb", 0);
    if (stFile.p_vCurrent)
    {
        FUN_0044AF00(p_stGF);
        stJpg.cinfo.err = jpeg_std_error(&stJpg.jerr.pub);
        jpeg_create_compress(&stJpg.cinfo);
        jpeg_stdio_dest(&stJpg.cinfo, (FILE *)&stFile);
        stJpg.cinfo.image_width = p_stGF->lWidth;
        stJpg.cinfo.image_height = p_stGF->lHeight;
        stJpg.cinfo.input_components = 3;
        stJpg.cinfo.in_color_space = JCS_RGB;
        jpeg_set_defaults(&stJpg.cinfo);
        jpeg_start_compress(&stJpg.cinfo, TRUE);
        row_stride = p_stGF->lWidth * 3;
        while (stJpg.cinfo.next_scanline < stJpg.cinfo.image_height)
        {
            row_pointer[0] = &p_stGF->p_ucBitMap[stJpg.cinfo.next_scanline * row_stride];
            jpeg_write_scanlines(&stJpg.cinfo, row_pointer, 1);
        }
        jpeg_finish_compress(&stJpg.cinfo);
        jpeg_destroy_compress(&stJpg.cinfo);
        FUN_0044DB10(&stFile);
        FUN_0044AF00(p_stGF);
    }
}

void FUN_0044C070(j_common_ptr cinfo)
{
    struct my_error_mgr *myerr = (struct my_error_mgr *)cinfo->err;

    longjmp(myerr->setjmp_buffer, 1);
}

void FUN_0044C090(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    char szFileName[260];
    tdstUnknown0044BF20 stJpg;
    FIL_tdstMemFile stFile;
    JSAMPARRAY buffer;
    int row_stride;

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
    stJpg.image_data = NULL;
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucUnknown4 = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->lWidth = 0;
    p_stGF->lHeight = 0;
    p_stGF->lUnknown10 = 0;
    if (stFile.p_vCurrent)
    {
        stJpg.dinfo.err = jpeg_std_error(&stJpg.jerr.pub);
        stJpg.jerr.pub.error_exit = FUN_0044C070;
        if (!setjmp(stJpg.jerr.setjmp_buffer))
        {
            jpeg_create_decompress(&stJpg.dinfo);
            jpeg_stdio_src(&stJpg.dinfo, (FILE *)&stFile);
            if (jpeg_read_header(&stJpg.dinfo, TRUE))
            {
                if (stJpg.jerr.pub.num_warnings)
                {
                    jpeg_destroy_decompress(&stJpg.dinfo);
                    FUN_0044DB10(&stFile);
                    return;
                }
                jpeg_start_decompress(&stJpg.dinfo);
                p_stGF->ucBytesPerPixel = stJpg.dinfo.output_components;
                p_stGF->lWidth = stJpg.dinfo.image_width;
                p_stGF->lHeight = stJpg.dinfo.image_height;
                p_stGF->lUnknown10 = 0x378;
                stJpg.image_data = (unsigned char *)HMU_fn_p_vMalloc(stJpg.dinfo.image_height * stJpg.dinfo.image_width * stJpg.dinfo.output_components, 1);
                row_stride = stJpg.dinfo.output_width * stJpg.dinfo.output_components;
                buffer = (*stJpg.dinfo.mem->alloc_sarray)((j_common_ptr)&stJpg.dinfo, JPOOL_IMAGE, row_stride, 1);
                if (stJpg.image_data && buffer)
                {
                    while (stJpg.dinfo.output_scanline < stJpg.dinfo.output_height)
                    {
                        jpeg_read_scanlines(&stJpg.dinfo, buffer, 1);
                        memcpy(stJpg.image_data + (stJpg.dinfo.output_scanline - 1) * row_stride, buffer[0], row_stride);
                    }
                }
            }
            jpeg_destroy_decompress(&stJpg.dinfo);
        }
        FUN_0044DB10(&stFile);
        p_stGF->p_ucBitMap = stJpg.image_data;
        if (stJpg.image_data)
            FUN_0044AF00(p_stGF);
    }
}

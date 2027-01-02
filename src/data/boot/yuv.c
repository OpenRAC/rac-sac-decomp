/* Tracks whether the chroma table pairs have been exchanged. */
s32 yuv_chroma_swapped[1] = {0}; /* D_001B7870 */

/* A change triggers rebuilding the packed channel tables. */
s32 yuv_color_key[1] = {
#include "data_inc/D_001B7874.inc"
};

/* A change triggers rebuilding the luma clamp tables. */
s32 yuv_luma_key[1] = {
#include "data_inc/D_001B7878.inc"
};

/* Prevents rebuilding the chroma contribution tables. */
s32 yuv_tables_ready[1] = {0}; /* D_001B787C */

/* Opaque full word blits pass this format to the converter. */
YuvBlitFormat yuv_format_32bpp[1] = {
#include "data_inc/D_001B7880.inc"
};

/* Full word blits with alpha pass this format to the converter. */
YuvBlitFormat yuv_format_32abpp[1] = {
#include "data_inc/D_001B78A0.inc"
};

/* Opaque halfword blits pass this format to the converter. */
YuvBlitFormat yuv_format_16bpp[1] = {
#include "data_inc/D_001B78C0.inc"
};

/* Halfword blits with an alpha bit pass this format to the converter. */
YuvBlitFormat yuv_format_16a1bpp[1] = {
#include "data_inc/D_001B78E0.inc"
};

/* Each row maps chroma samples to a channel contribution. */
s32 YUVTables[1024] = {0}; /* YUVTables */

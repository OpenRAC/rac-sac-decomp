/* Text of each file error; the program can replace them. */
TextAddress file_error_names[4] = {
#include "data_inc/D_L01_002802E8.inc"
};

/* Set while the automatic cache reads a file. */
u8 file_cache_loading[1] = {0}; /* D_L01_002802F8 */

char file_error_name_dirty_disc[32] = {
#include "data_inc/D_L01_002C67F0.inc"
};

char file_error_name_no_disc[24] = {
#include "data_inc/D_L01_002C6810.inc"
};

char file_error_name_wrong_disc[32] = {
#include "data_inc/D_L01_002C6828.inc"
};

char file_error_name_loading[24] = {
#include "data_inc/D_L01_002C6848.inc"
};

char file_read_mode[8] = {
#include "data_inc/D_L01_002C6870.inc"
};

char file_opening_format[24] = {
#include "data_inc/D_L01_002C6878.inc"
};

char file_path_join_format[8] = {
#include "data_inc/D_L01_002C6890.inc"
};

/* Source path and function texts that no code names. */
char ape_file_source_texts[128] = {
#include "data_inc/D_L01_002C6898.inc"
};

char file_allocation_failure_format[56] = {
#include "data_inc/D_L01_002C6918.inc"
};

VirtualEntry _vt$7ApeFile[8] = {
#include "data_inc/_vt$7ApeFile.inc"
};

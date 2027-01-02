char z_incompatible_version_message[24] = {
#include "data_inc/D_L01_002D41E8.inc"
};

char z_buffer_error_message[16] = {
#include "data_inc/D_L01_002D4200.inc"
};

char z_insufficient_memory_message[24] = {
#include "data_inc/D_L01_002D4210.inc"
};

char z_data_error_message[16] = {
#include "data_inc/D_L01_002D4228.inc"
};

char z_stream_error_message[16] = {
#include "data_inc/D_L01_002D4238.inc"
};

char z_file_error_message[16] = {
#include "data_inc/D_L01_002D4248.inc"
};

/* The message of a status without one. */
char z_empty_message[8] = {0}; /* D_L01_002D4258 */

char z_stream_end_message[16] = {
#include "data_inc/D_L01_002D4260.inc"
};

char z_need_dictionary_message[16] = {
#include "data_inc/D_L01_002D4270.inc"
};

char zlib_version_text[8] = {
#include "data_inc/D_L01_002D4280.inc"
};

/* Messages of the library, from the highest status to the lowest. */
TextAddress z_errmsg[10] = {
#include "data_inc/z_errmsg.inc"
};

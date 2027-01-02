/* Number of bytes waiting for formatted output. */
s32 vfprintf_buffer_used[1] = {0}; /* D_001CFC78 */

/* Address of the next byte written by formatted output. */
ByteAddress vfprintf_buffer_cursor[1] = {
#include "data_inc/D_001CFC7C.inc"
};

/* Source of the padding with blanks. */
char vfprintf_blanks[16] = {
#include "data_inc/D_00204ED0.inc"
};

/* Source of the padding with zeroes. */
char vfprintf_zeroes[16] = {
#include "data_inc/D_00204EE0.inc"
};

char vfprintf_lower_digits[24] = {
#include "data_inc/D_00204EF0.inc"
};

char vfprintf_null_text[8] = {
#include "data_inc/D_00204F08.inc"
};

char vfprintf_upper_digits[24] = {
#include "data_inc/D_00204F10.inc"
};

char vfprintf_bad_base_message[40] = {
#include "data_inc/D_00204F28.inc"
};

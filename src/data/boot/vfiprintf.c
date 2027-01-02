/* Number of bytes waiting for integer formatted output. */
s32 vfiprintf_buffer_used[1] = {0}; /* D_001CFC80 */

/* Address of the next byte written by integer formatted output. */
ByteAddress vfiprintf_buffer_cursor[1] = {
#include "data_inc/D_001CFC84.inc"
};

/* Source of the padding with blanks. */
char vfiprintf_blanks[16] = {
#include "data_inc/D_002050C0.inc"
};

/* Source of the padding with zeroes. */
char vfiprintf_zeroes[16] = {
#include "data_inc/D_002050D0.inc"
};

char vfiprintf_lower_digits[24] = {
#include "data_inc/D_002050E0.inc"
};

char vfiprintf_null_text[8] = {
#include "data_inc/D_002050F8.inc"
};

char vfiprintf_upper_digits[24] = {
#include "data_inc/D_00205100.inc"
};

char vfiprintf_bad_base_message[40] = {
#include "data_inc/D_00205118.inc"
};

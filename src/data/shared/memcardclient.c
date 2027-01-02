/* State of the memory card client. */
DataAddress memcard_client[1] = {0}; /* D_L01_0027E2C4 */

/* Holds automatic saves back. */
u8 memcard_auto_save_queueing[1] = {0}; /* D_L01_0027E2C8 */

/* Set while a held automatic save waits. */
u8 memcard_auto_save_queued[3] = {0}; /* D_L01_0027E2C9 */

/* Argument of the automatic save that waits. */
s32 memcard_queued_auto_save_slot[1] = {0}; /* D_L01_0027E2CC */

char save_play_time_format[16] = {
#include "data_inc/D_L01_002BD270.inc"
};

char save_text_format[8] = {
#include "data_inc/D_L01_002BD280.inc"
};

char save_bolts_format[8] = {
#include "data_inc/D_L01_002BD288.inc"
};

char save_short_number_format[16] = {
#include "data_inc/D_L01_002BD290.inc"
};

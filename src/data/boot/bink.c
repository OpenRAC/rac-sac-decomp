/* The sound system setter calls this factory with the driver. */
DataAddress bink_sound_factory[1] = {0}; /* D_001B2D20 */

/* Movie opening calls this function for selected audio tracks. */
DataAddress bink_open_sound[1] = {0}; /* D_001B2D24 */

/* Successful sound opens increment this count which limits driver changes. */
s32 bink_open_sound_count[1] = {0}; /* D_001B2D28 */

/* Movie operations suspend and resume file callbacks through this handler. */
s32 bink_io_handler[1] = {0}; /* D_001B2D2C */

/* Movie opening registers sound callbacks with this handler. */
s32 bink_sound_handler[1] = {0}; /* D_001B2D30 */

/* Movie opening consumes this optional playback rate. */
s32 bink_rate_override[1] = {
#include "data_inc/D_001B2D34.inc"
};

/* Movie opening consumes this optional buffer size. */
s32 bink_io_size_override[1] = {
#include "data_inc/D_001B2D38.inc"
};

/* Movie opening consumes this optional simulation setting. */
s32 bink_simulate_override[1] = {
#include "data_inc/D_001B2D3C.inc"
};

/* Selects how many requested audio track identifiers to match. */
u32 bink_track_count[2] = {
#include "data_inc/D_001B2D40.inc"
};

/* Movie opening compares requested identifiers with the available tracks. */
s32 bink_track_ids[8] = {0}; /* D_001B2D48 */

/* Movie opening consumes and clears this file open callback. */
DataAddress bink_io_override[2] = {0}; /* D_001B2D68 */

/* Movie file kept inside the program. */
u32 bink_builtin_movie[3716] = {
#include "data_inc/D_001B2D70.inc"
};

/* The bit reader selects a code table by stream index. */
ByteAddress bink_code_tables[16] = {
#include "data_inc/D_001B6780.inc"
};

/* Head of the linked list of open sound tracks. */
DataAddress bink_sound_list[2] = {0}; /* D_001B7970 */

/* Run lengths in groups of eight coefficients indexed by the run code. */
u8 bink_audio_run_lengths[16] = {
#include "data_inc/D_001B7978.inc"
};

/* Band boundaries compared with half the sample rate. */
u32 bink_audio_band_frequencies[26] = {
#include "data_inc/D_001B7988.inc"
};

/* Band scales indexed by the code read from the audio stream. */
f32 bink_audio_band_scales[256] = {
#include "data_inc/D_001B79F0.inc"
};

/* Powers of two indexed by the scale code of the audio stream. */
f32 bink_audio_scales[24] = {
#include "data_inc/D_001B7DF0.inc"
};

char bink_open_error_message[24] = {
#include "data_inc/D_001FBD70.inc"
};

char bink_mark_error_message[24] = {
#include "data_inc/D_001FBD88.inc"
};

char bink_empty_error_message[56] = {
#include "data_inc/D_001FBDA0.inc"
};

char bink_memory_error_message[16] = {
#include "data_inc/D_001FBDD8.inc"
};

char bink_header_error_message[88] = {
#include "data_inc/D_001FBDE8.inc"
};

/* Codes of every table of the bit reader, which finds them through the table of addresses. */
u8 bink_codes[984] = {
#include "data_inc/D_001FBE40.inc"
};

/* Longest code length in bits for each video code table. */
u8 bink_code_lengths[16] = {
#include "data_inc/D_001FC218.inc"
};

/* Repeat count indexed by the block repeat symbol. */
u8 bink_block_repeat_counts[8] = {
#include "data_inc/D_001FC228.inc"
};

/* Masks selecting the second color for four pixels. */
u32 bink_second_color_masks[16] = {
#include "data_inc/D_001FC230.inc"
};

/* Masks selecting the first color for four pixels. */
u32 bink_first_color_masks[16] = {
#include "data_inc/D_001FC270.inc"
};

/* Masks selecting the second color for pixel pairs. */
u32 bink_second_pair_masks[4] = {
#include "data_inc/D_001FC2B0.inc"
};

/* Masks selecting the first color for pixel pairs. */
u32 bink_first_pair_masks[4] = {
#include "data_inc/D_001FC2C0.inc"
};

/* Quality selects a row of integer scales for the inverse transform. */
s32 bink_idct_quality_tables[1032] = {
#include "data_inc/D_001FE420.inc"
};

/* Quality selects a row of integer scales for the inverse transform of a difference block. */
s32 bink_motion_scales[1024] = {
#include "data_inc/D_001FF440.inc"
};

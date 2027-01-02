/* Frame rate of the subtitle times. */
f32 subtitle_rate[1] = {
#include "data_inc/D_L01_0026A5C4.inc"
};

/* Frame rate of the scenes. */
f32 subtitle_update_rate[1] = {
#include "data_inc/D_L01_0026A5C8.inc"
};

/* Whether the next subtitle comes before the whole text was read. */
u8 subtitle_is_over[4] = {0}; /* D_L01_0026A5CC */

/* Subtitle that was found last. */
DataAddress subtitle_last[1] = {0}; /* D_L01_0026A5D0 */

/* Text buffer that takes the next part. */
s8 subtitle_next_buffer[4] = {0}; /* D_L01_0026A5D4 */

/* First character of the last part. */
u32 subtitle_last_start[1] = {0}; /* D_L01_0026A5D8 */

/* Last character of the last part. */
u32 subtitle_last_end[1] = {0}; /* D_L01_0026A5DC */

HUD_BoundingBox16 g_SubtitleBox[1] = {
#include "data_inc/g_SubtitleBox.inc"
};

/* Music object that plays on each channel. */
u32 level_music_channels[2] = {0}; /* D_L01_0026C190 */

/* Stream of the voice that plays over the music. */
DataAddress level_music_voice_stream[2] = {0}; /* D_L01_0026C198 */

/* Name of the voice that waits to be started. */
char level_music_voice_name[256] = {0}; /* D_L01_0026C1A0 */

/* Updates to wait before the music of a level starts. */
s32 level_music_start_delay[1] = {0}; /* D_L01_0026C2A0 */

f32 level_music_ambient_scale[1] = {
#include "data_inc/D_L01_0026C2A4.inc"
};

/* Volume of the music while a voice plays. */
f32 level_music_ducked_volume[1] = {
#include "data_inc/D_L01_0026C2AC.inc"
};

/* Set when a stream could not be opened. */
u8 level_music_open_failed[1] = {0}; /* D_L01_0026C2B0 */

char level_music_class_name[16] = {
#include "data_inc/D_L01_002A8610.inc"
};

char level_music_name_format[8] = {
#include "data_inc/D_L01_002A8688.inc"
};

char level_music_pvars_name[16] = {
#include "data_inc/D_L01_002AABF8.inc"
};

MobyTypeInfo LevelMusic_typeInfo[1] = {
#include "data_inc/LevelMusic_typeInfo.inc"
};

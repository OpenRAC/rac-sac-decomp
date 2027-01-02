u8 sound_is_up[1] = {0}; /* D_L01_00255094 */

u8 sounds_paused[3] = {0}; /* D_L01_00255095 */

/* By language. */
TextAddress sound_language_codes[5] = {
#include "data_inc/D_L01_00255128.inc"
};

/* Channel from which the search for a free one goes on. */
s32 positional_channel_cursor[1] = {
#include "data_inc/D_L01_0025513C.inc"
};

char libsd_module_name[16] = {
#include "data_inc/D_L01_00298638.inc"
};

char fmod_module_name[16] = {
#include "data_inc/D_L01_00298648.inc"
};

char sound_create_source_text[88] = {
#include "data_inc/D_L01_00298658.inc"
};

char fmod_version_message[64] = {
#include "data_inc/D_L01_002986B0.inc"
};

char sfx_channel_group_name[8] = {
#include "data_inc/D_L01_002986F0.inc"
};

char music_channel_group_name[8] = {
#include "data_inc/D_L01_002986F8.inc"
};

char ambience_channel_group_name[16] = {
#include "data_inc/D_L01_00298700.inc"
};

char voice_channel_group_name[8] = {
#include "data_inc/D_L01_00298710.inc"
};

char sound_bank_open_mode[8] = {
#include "data_inc/D_L01_00298780.inc"
};

char sound_bank_data_alloc_message[72] = {
#include "data_inc/D_L01_002987C8.inc"
};

char sound_bank_header_alloc_message[72] = {
#include "data_inc/D_L01_00298810.inc"
};

char sound_bank_read_message[56] = {
#include "data_inc/D_L01_00298920.inc"
};

char sound_bank_open_message[48] = {
#include "data_inc/D_L01_00298958.inc"
};

char sound_bank_duplicate_message[40] = {
#include "data_inc/D_L01_00298988.inc"
};

char sound_not_initialized_message[32] = {
#include "data_inc/D_L01_002989B0.inc"
};

char load_bank_memory_source_text[64] = {
#include "data_inc/D_L01_002989D0.inc"
};

char sound_looping_mismatch_message[80] = {
#include "data_inc/D_L01_00298A10.inc"
};

char play_positional_source_text[240] = {
#include "data_inc/D_L01_00298A60.inc"
};

char sound_handle_alloc_message[48] = {
#include "data_inc/D_L01_00298B50.inc"
};

char sound_pointer_source_text[80] = {
#include "data_inc/D_L01_00298C98.inc"
};

char sound_bank_map_name[104] = {
#include "data_inc/D_L01_0029C778.inc"
};

/* Key of an opera line and its track. */
SignatureTrack opera_stream_tracks[7] = {
#include "data_inc/D_L01_0029CA10.inc"
};

/* Key of a level stream and its track. */
SignatureTrack level_stream_tracks[92] = {
#include "data_inc/D_L01_0029CA48.inc"
};

/* Key of a voice line and its track. */
SignatureTrack voice_stream_tracks[402] = {
#include "data_inc/D_L01_0029CD28.inc"
};

char sound_emitter_class_name[16] = {
#include "data_inc/D_L01_002A97D8.inc"
};

char sound_emitter_pvars_name[24] = {
#include "data_inc/D_L01_002ADD00.inc"
};

MobyTypeInfo SoundEmitter_typeInfo[1] = {
#include "data_inc/SoundEmitter_typeInfo.inc"
};

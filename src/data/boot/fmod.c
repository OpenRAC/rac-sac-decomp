/* Set until the semaphore of the sleep function has been created. */
s32 fmod_sleep_sema_missing[1] = {
#include "data_inc/D_001B7E64.inc"
};

/* Points to the heap settings inside the shared state. */
DataAddress fmod_heap_settings[2] = {0}; /* D_001B7E90 */

u32 D_001B7F24[17] = {0}; /* D_001B7F24 */

/* Sound output object that owns the pool of sound memory. */
DataAddress fmod_ps2_active_output[1] = {0}; /* D_001B8104 */

/* Updates of the voices sent to the sound processor. */
s32 fmod_ps2_voice_update_count[1] = {0}; /* D_001B810C */

char fmod_version_error_format[64] = {
#include "data_inc/D_001FB8F8.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_global_header_texts[48] = {
#include "data_inc/D_00200480.inc"
};

char fmod_global_source[16] = {
#include "data_inc/D_002004B0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_memory_header_texts[48] = {
#include "data_inc/D_002004C0.inc"
};

char fmod_memory_source[24] = {
#include "data_inc/D_002004F0.inc"
};

/* File and line given to the report callback. */
char fmod_memory_place_format[8] = {
#include "data_inc/D_00200508.inc"
};

char fmod_channel_group_source[32] = {
#include "data_inc/D_00200600.inc"
};

/* Name reported for a group without one. */
char fmod_channel_group_missing_name[8] = {
#include "data_inc/D_00200620.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_channel_header_texts[48] = {
#include "data_inc/D_00200650.inc"
};

/* Jump table of a switch. */
u32 D_00200680[8] = {
#include "data_inc/D_00200680.inc"
};

/* Jump table of a switch. */
u32 D_002006A0[12] = {
#include "data_inc/D_002006A0.inc"
};

/* Jump table of a switch. */
u32 D_002006D0[12] = {
#include "data_inc/D_002006D0.inc"
};

/* Jump table of a switch. */
u32 D_00200700[12] = {
#include "data_inc/D_00200700.inc"
};

/* Jump table of a switch. */
u32 D_00200730[12] = {
#include "data_inc/D_00200730.inc"
};

/* Jump table of a switch. */
u32 D_00200760[12] = {
#include "data_inc/D_00200760.inc"
};

/* Texts of a library header that no code of these units reads. */
char D_002007B0[96] = {
#include "data_inc/D_002007B0.inc"
};

/* Jump table of a switch. */
u32 D_00200810[8] = {
#include "data_inc/D_00200810.inc"
};

/* Jump table of a switch. */
u32 D_00200830[8] = {
#include "data_inc/D_00200830.inc"
};

/* Jump table of a switch. */
u32 D_00200850[8] = {
#include "data_inc/D_00200850.inc"
};

/* Jump table of a switch. */
u32 D_00200870[8] = {
#include "data_inc/D_00200870.inc"
};

/* Jump table of a switch. */
u32 D_00200890[8] = {
#include "data_inc/D_00200890.inc"
};

/* Jump table of a switch. */
u32 D_002008B0[8] = {
#include "data_inc/D_002008B0.inc"
};

/* Jump table of a switch. */
u32 D_002008D0[8] = {
#include "data_inc/D_002008D0.inc"
};

/* Jump table of a switch. */
u32 D_002008F0[8] = {
#include "data_inc/D_002008F0.inc"
};

/* Texts of a library header that no code of these units reads. */
char D_002009D0[96] = {
#include "data_inc/D_002009D0.inc"
};

/* Empty source name passed when the shared memory is released. */
char fmod_global_empty_source[8] = {0}; /* D_00200A60 */

/* Source name of a library header that no code of this unit reads. */
char D_00200A68[24] = {
#include "data_inc/D_00200A68.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_os_misc_header_texts[48] = {
#include "data_inc/D_00200AA0.inc"
};

char fmod_os_misc_source[24] = {
#include "data_inc/D_00200AD0.inc"
};

/* Start of the file names that are looked up on the disc. */
char fmod_file_disc_prefix[8] = {
#include "data_inc/D_00200AE8.inc"
};

char fmod_file_version_suffix[8] = {
#include "data_inc/D_00200AF0.inc"
};

char fmod_file_host_prefix[8] = {
#include "data_inc/D_00200AF8.inc"
};

char fmod_file_host_device[8] = {
#include "data_inc/D_00200B00.inc"
};

char fmod_file_open_timeout_format[96] = {
#include "data_inc/D_00200B08.inc"
};

char disc_error_unknown_text[16] = {
#include "data_inc/D_00200B68.inc"
};

char disc_error_query_text[40] = {
#include "data_inc/D_00200B78.inc"
};

char disc_error_missing_file_text[16] = {
#include "data_inc/D_00200BA0.inc"
};

char disc_error_aborted_text[24] = {
#include "data_inc/D_00200BB0.inc"
};

char disc_error_busy_text[24] = {
#include "data_inc/D_00200BC8.inc"
};

char disc_error_wrong_disc_text[40] = {
#include "data_inc/D_00200BE0.inc"
};

char disc_error_sector_text[32] = {
#include "data_inc/D_00200C08.inc"
};

char disc_error_read_text[32] = {
#include "data_inc/D_00200C28.inc"
};

char disc_error_cover_text[32] = {
#include "data_inc/D_00200C48.inc"
};

char disc_error_command_text[32] = {
#include "data_inc/D_00200C68.inc"
};

char fmod_file_open_error_format[64] = {
#include "data_inc/D_00200C88.inc"
};

char fmod_file_read_size_message[64] = {
#include "data_inc/D_00200CC8.inc"
};

char fmod_file_read_timeout_format[96] = {
#include "data_inc/D_00200D08.inc"
};

char fmod_file_read_count_format[120] = {
#include "data_inc/D_00200D68.inc"
};

char fmod_file_read_clamp_message[56] = {
#include "data_inc/D_00200DE0.inc"
};

char fmod_file_seek_error_format[72] = {
#include "data_inc/D_00200E18.inc"
};

/* The thread created with this name is kept as the one that must not wait. */
char fmod_async_thread_compared_name[40] = {
#include "data_inc/D_00200E60.inc"
};

char fmod_thread_delete_error_format[88] = {
#include "data_inc/D_00200E88.inc"
};

/* Jump table of a switch. */
u32 D_00200EE0[6] = {
#include "data_inc/D_00200EE0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_plugin_header_texts[48] = {
#include "data_inc/D_00200EF8.inc"
};

char fmod_plugin_source[24] = {
#include "data_inc/D_00200F28.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_reverb_header_texts[48] = {
#include "data_inc/D_00200F58.inc"
};

/* Settings given to the slots of a new reverb object. */
ReverbSettings fmod_reverb_slot_defaults[1] = {
#include "data_inc/D_00200F88.inc"
};

/* Settings given to every voice of a new reverb object. */
ReverbChannelSettings fmod_reverb_voice_defaults[1] = {
#include "data_inc/D_00201008.inc"
};

char fmod_reverb_source[24] = {
#include "data_inc/D_00201058.inc"
};

/* Settings given to a channel that is reset; the flag of its slot is added. */
ReverbChannelSettings fmod_reverb_channel_defaults[1] = {
#include "data_inc/D_00201070.inc"
};

/* Texts of a library header that no code of these units reads. */
char D_002010E8[144] = {
#include "data_inc/D_002010E8.inc"
};

char fmod_sound_group_source[32] = {
#include "data_inc/D_00201178.inc"
};

/* Name reported for a group without one. */
char fmod_sound_group_missing_name[8] = {
#include "data_inc/D_00201198.inc"
};

/* Exception text of a library header that no code of this unit reads. */
char D_002011A0[16] = {
#include "data_inc/D_002011A0.inc"
};

/* Name reported for a mark without one. */
char fmod_sync_point_empty_name[8] = {0}; /* D_002011B0 */

/* Source name of a library header that no code of this unit reads. */
char D_002011B8[24] = {
#include "data_inc/D_002011B8.inc"
};

char fmod_sound_source[24] = {
#include "data_inc/D_002011D0.inc"
};

/* Name reported for a sound without one. */
char fmod_sound_missing_name[8] = {
#include "data_inc/D_002011E8.inc"
};

/* Jump table of a switch. */
u32 D_002011F0[12] = {
#include "data_inc/D_002011F0.inc"
};

/* Jump table of a switch. */
u32 D_00201220[12] = {
#include "data_inc/D_00201220.inc"
};

/* Jump table of a switch. */
u32 D_00201250[12] = {
#include "data_inc/D_00201250.inc"
};

/* Jump table of a switch. */
u32 D_00201280[12] = {
#include "data_inc/D_00201280.inc"
};

/* Jump table of a switch. */
u32 D_002012B0[12] = {
#include "data_inc/D_002012B0.inc"
};

/* Jump table of a switch. */
u32 D_002012E0[12] = {
#include "data_inc/D_002012E0.inc"
};

/* Jump table of a switch. */
u32 D_002014B0[12] = {
#include "data_inc/D_002014B0.inc"
};

/* Jump table of a switch. */
u32 D_002014E0[12] = {
#include "data_inc/D_002014E0.inc"
};

/* Jump table of a switch. */
u32 D_00201510[11] = {
#include "data_inc/D_00201510.inc"
};

u32 D_0020153C[1] = {0}; /* D_0020153C */

/* Texts of a library header that no code of this unit reads. */
char fmod_string_header_texts[48] = {
#include "data_inc/D_00201540.inc"
};

char fmod_string_source[24] = {
#include "data_inc/D_00201570.inc"
};

/* Empty source name passed with the shared buffer memory. */
char fmod_system_empty_source[8] = {0}; /* D_002015A0 */

/* Source name of a library header that no code of this unit reads. */
char D_002015A8[24] = {
#include "data_inc/D_002015A8.inc"
};

char fmod_system_source[24] = {
#include "data_inc/D_002015C0.inc"
};

/* Tag that gives a sound its name. */
char fmod_title_tag_name[8] = {
#include "data_inc/D_002015D8.inc"
};

/* Second tag that can give a sound its name. */
char fmod_short_title_tag_name[16] = {
#include "data_inc/D_002015E0.inc"
};

/* Jump table of a switch. */
u32 D_002015F0[12] = {
#include "data_inc/D_002015F0.inc"
};

/* Jump table of a switch. */
u32 D_00201620[12] = {
#include "data_inc/D_00201620.inc"
};

/* Jump table of a switch. */
u32 D_00201650[12] = {
#include "data_inc/D_00201650.inc"
};

/* Jump table of a switch. */
u32 D_00201680[8] = {
#include "data_inc/D_00201680.inc"
};

char fmod_master_group_name[24] = {
#include "data_inc/D_002016A0.inc"
};

char fmod_stream_thread_name[24] = {
#include "data_inc/D_002016B8.inc"
};

/* Reverb settings of a system that starts. */
ReverbSettings fmod_system_reverb_defaults[1] = {
#include "data_inc/D_002016D0.inc"
};

/* A group with this name is also kept by the sound output. */
char fmod_music_group_name[8] = {
#include "data_inc/D_00201750.inc"
};

/* Virtual table of a class without a name. */
VirtualEntry D_00201758[3] = {
#include "data_inc/D_00201758.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_thread_header_texts[48] = {
#include "data_inc/D_00201770.inc"
};

/* Name of a thread that is started without one. */
char fmod_thread_missing_name[8] = {
#include "data_inc/D_002017A0.inc"
};

char fmod_thread_source[24] = {
#include "data_inc/D_002017A8.inc"
};

/* Jump table of a switch. */
u32 D_002017E0[6] = {
#include "data_inc/D_002017E0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_speaker_levels_header_texts[48] = {
#include "data_inc/D_002017F8.inc"
};

char fmod_speaker_levels_source[40] = {
#include "data_inc/D_00201828.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_async_header_texts[48] = {
#include "data_inc/D_00201870.inc"
};

char fmod_async_source[24] = {
#include "data_inc/D_002018A0.inc"
};

char fmod_async_thread_name[40] = {
#include "data_inc/D_002018B8.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_channel_pool_header_texts[48] = {
#include "data_inc/D_002018E0.inc"
};

char fmod_channel_pool_source[32] = {
#include "data_inc/D_00201910.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_channel_stream_header_texts[48] = {
#include "data_inc/D_00201930.inc"
};

/* Jump table of a switch. */
u32 D_00201960[12] = {
#include "data_inc/D_00201960.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_codec_header_texts[48] = {
#include "data_inc/D_00201AD0.inc"
};

char fmod_codec_source[32] = {
#include "data_inc/D_00201B00.inc"
};

/* Jump table of a switch. */
u32 D_00201B20[12] = {
#include "data_inc/D_00201B20.inc"
};

/* Jump table of a switch. */
u32 D_00201B50[12] = {
#include "data_inc/D_00201B50.inc"
};

/* Jump table of a switch. */
u32 D_00201B80[12] = {
#include "data_inc/D_00201B80.inc"
};

/* Jump table of a switch. */
u32 D_00201BB0[12] = {
#include "data_inc/D_00201BB0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_bank_codec_header_texts[48] = {
#include "data_inc/D_00201C00.inc"
};

char fmod_bank_codec_name[16] = {
#include "data_inc/D_00201C30.inc"
};

/* Mark of the third version of a sound bank. */
char fmod_bank_third_mark[8] = {
#include "data_inc/D_00201C40.inc"
};

/* Mark of the fourth version of a sound bank. */
char fmod_bank_fourth_mark[8] = {
#include "data_inc/D_00201C48.inc"
};

/* Mark of the second version, which is refused. */
char fmod_bank_second_mark[8] = {
#include "data_inc/D_00201C50.inc"
};

char fmod_bank_codec_source[32] = {
#include "data_inc/D_00201C58.inc"
};

/* Mark of a block of sync points. */
char fmod_bank_sync_mark[8] = {
#include "data_inc/D_00201C78.inc"
};

/* Jump table of a switch. */
u32 D_00201C80[12] = {
#include "data_inc/D_00201C80.inc"
};

/* Jump table of a switch. */
u32 D_00201CB0[12] = {
#include "data_inc/D_00201CB0.inc"
};

/* Jump table of a switch. */
u32 D_00201CE0[11] = {
#include "data_inc/D_00201CE0.inc"
};

u32 D_00201D0C[1] = {0}; /* D_00201D0C */

/* Texts of a library header that no code of this unit reads. */
char fmod_user_codec_header_texts[48] = {
#include "data_inc/D_00201D10.inc"
};

char fmod_user_codec_name[32] = {
#include "data_inc/D_00201D40.inc"
};

/* Jump table of a switch. */
u32 D_00201D60[12] = {
#include "data_inc/D_00201D60.inc"
};

/* Jump table of a switch. */
u32 D_00201D90[11] = {
#include "data_inc/D_00201D90.inc"
};

u32 D_00201DBC[1] = {0}; /* D_00201DBC */

/* Texts of a library header that no code of this unit reads. */
char fmod_vag_codec_header_texts[48] = {
#include "data_inc/D_00201DC0.inc"
};

char fmod_vag_codec_name[16] = {
#include "data_inc/D_00201DF0.inc"
};

/* Compared with the start of the file header. */
char fmod_vag_codec_mark[8] = {
#include "data_inc/D_00201E00.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_file_header_texts[48] = {
#include "data_inc/D_00201E08.inc"
};

char fmod_file_thread_name[24] = {
#include "data_inc/D_00201E38.inc"
};

char fmod_file_source[24] = {
#include "data_inc/D_00201E50.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_disk_file_header_texts[48] = {
#include "data_inc/D_00201EC0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_memory_file_header_texts[48] = {
#include "data_inc/D_00201F50.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_null_file_header_texts[48] = {
#include "data_inc/D_00201FD8.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_user_file_header_texts[48] = {
#include "data_inc/D_00202060.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_metadata_header_texts[48] = {
#include "data_inc/D_002020E8.inc"
};

char fmod_metadata_source[32] = {
#include "data_inc/D_00202118.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_output_emulated_header_texts[48] = {
#include "data_inc/D_00202138.inc"
};

char fmod_output_emulated_source[32] = {
#include "data_inc/D_00202168.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_output_polled_header_texts[48] = {
#include "data_inc/D_002021A8.inc"
};

char fmod_mixer_thread_name[24] = {
#include "data_inc/D_002021D8.inc"
};

/* Empty source name passed when sound memory is given back. */
char fmod_ps2_sound_memory_empty_source[8] = {0}; /* D_00202220 */

/* Source name of a library header that no code of this unit reads. */
char D_00202228[24] = {
#include "data_inc/D_00202228.inc"
};

char fmod_ps2_output_name[16] = {
#include "data_inc/D_00202240.inc"
};

char fmod_ps2_command_error_message[72] = {
#include "data_inc/D_00202250.inc"
};

char fmod_ps2_driver_name[24] = {
#include "data_inc/D_00202298.inc"
};

/* Reverb settings sent when the sound output starts. */
ReverbSettings fmod_ps2_start_reverb_settings[1] = {
#include "data_inc/D_002022B0.inc"
};

char fmod_ps2_output_source[24] = {
#include "data_inc/D_00202330.inc"
};

/* Reverb settings sent when the sound output stops. */
ReverbSettings fmod_ps2_stop_reverb_settings[1] = {
#include "data_inc/D_00202348.inc"
};

/* Texts of a library header that no code of these units reads. */
char D_002023C8[96] = {
#include "data_inc/D_002023C8.inc"
};

char fmod_plugin_factory_source[32] = {
#include "data_inc/D_00202428.inc"
};

/* Exception text of a library header that no code of this unit reads. */
char D_00202448[16] = {
#include "data_inc/D_00202448.inc"
};

/* Empty source name passed when sound memory is given back. */
char fmod_ps2_sample_empty_source[8] = {0}; /* D_00202458 */

/* Source name of a library header that no code of this unit reads. */
char D_00202460[24] = {
#include "data_inc/D_00202460.inc"
};

/* Exception text of a library header that no code of this unit reads. */
char D_00202630[16] = {
#include "data_inc/D_00202630.inc"
};

/* Empty source name passed when the shared buffer memory is released. */
char fmod_sample_empty_source[8] = {0}; /* D_00202640 */

/* Source name of a library header that no code of this unit reads. */
char D_00202648[24] = {
#include "data_inc/D_00202648.inc"
};

/* Jump table of a switch. */
u32 D_00202660[12] = {
#include "data_inc/D_00202660.inc"
};

/* Jump table of a switch. */
u32 D_00202690[12] = {
#include "data_inc/D_00202690.inc"
};

/* Jump table of a switch. */
u32 D_002026C0[10] = {
#include "data_inc/D_002026C0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_stream_header_texts[48] = {
#include "data_inc/D_002028A0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_wide_string_header_texts[48] = {
#include "data_inc/D_00202A70.inc"
};

char fmod_wide_string_source[24] = {
#include "data_inc/D_00202AA0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_channel_emulated_header_texts[48] = {
#include "data_inc/D_00202AB8.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_channel_ps2_header_texts[48] = {
#include "data_inc/D_00202C20.inc"
};

/* Jump table of a switch. */
u32 D_00202C50[12] = {
#include "data_inc/D_00202C50.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_channel_real_header_texts[48] = {
#include "data_inc/D_00202DC0.inc"
};

/* Jump table of a switch. */
u32 D_00202DF0[8] = {
#include "data_inc/D_00202DF0.inc"
};

/* Jump table of a switch. */
u32 D_00202E10[12] = {
#include "data_inc/D_00202E10.inc"
};

/* Jump table of a switch. */
u32 D_00202E40[12] = {
#include "data_inc/D_00202E40.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_channel_manual_header_texts[48] = {
#include "data_inc/D_00202FB0.inc"
};

/* Jump table of a switch. */
u32 D_00202FE0[8] = {
#include "data_inc/D_00202FE0.inc"
};

/* Jump table of a switch. */
u32 D_00203000[8] = {
#include "data_inc/D_00203000.inc"
};

char fmod_command_no_handler_message[88] = {
#include "data_inc/D_00203158.inc"
};

char fmod_command_reply_sema_error_message[96] = {
#include "data_inc/D_002031B0.inc"
};

char fmod_command_send_sema_error_message[96] = {
#include "data_inc/D_00203210.inc"
};

char fmod_command_thread_name[32] = {
#include "data_inc/D_00203270.inc"
};

char fmod_command_thread_error_message[88] = {
#include "data_inc/D_00203290.inc"
};

char fmod_command_version_error_format[104] = {
#include "data_inc/D_002032E8.inc"
};

/* Error text that no code of this unit reads. */
char D_00203350[144] = {
#include "data_inc/D_00203350.inc"
};

char fmod_transfer_source_error_format[112] = {
#include "data_inc/D_002033E0.inc"
};

char fmod_transfer_destination_error_format[112] = {
#include "data_inc/D_00203450.inc"
};

char fmod_transfer_length_error_format[112] = {
#include "data_inc/D_002034C0.inc"
};

char fmod_transfer_failed_format[80] = {
#include "data_inc/D_00203530.inc"
};

char fmod_command_source_error_format[96] = {
#include "data_inc/D_00203580.inc"
};

char fmod_command_destination_error_format[96] = {
#include "data_inc/D_002035E0.inc"
};

char fmod_command_length_error_format[96] = {
#include "data_inc/D_00203640.inc"
};

char fmod_command_send_failed_format[136] = {
#include "data_inc/D_002036A0.inc"
};

/* Texts of a library header that no code of this unit reads. */
char fmod_output_header_texts[48] = {
#include "data_inc/D_00203728.inc"
};

char fmod_output_source[24] = {
#include "data_inc/D_00203758.inc"
};

/* Command channels between the two processors. */
SoundCommandPort _4FMOD$FMOD_Command[3] = {0}; /* _4FMOD$FMOD_Command */

/* Description of the sound bank format. */
SoundCodecDescription _4FMOD$fsbcodec[1] = {0}; /* _4FMOD$fsbcodec */

/* State shared by every system of the sound library. */
DataAddress _4FMOD$gGlobal[2] = {
#include "data_inc/_4FMOD$gGlobal.inc"
};

/* Thread that started the sound output. */
s32 _4FMOD$gPS2MainThreadID[1] = {0}; /* _4FMOD$gPS2MainThreadID */

/* Description of the sound output of the console. */
SoundOutputDescription _4FMOD$ps2output[1] = {0}; /* _4FMOD$ps2output */

/* Description of the format read by user functions. */
SoundCodecDescription _4FMOD$usercodec[1] = {0}; /* _4FMOD$usercodec */

/* Description of the console sample format. */
SoundCodecDescription _4FMOD$vagcodec[1] = {0}; /* _4FMOD$vagcodec */

/* Lock of the list of background threads. */
DataAddress _Q24FMOD11AsyncThread$gAsyncCrit[1] = {0}; /* _Q24FMOD11AsyncThread$gAsyncCrit */

/* Head of the list of background threads. */
SoundListNode _Q24FMOD11AsyncThread$gAsyncHead[1] = {0}; /* _Q24FMOD11AsyncThread$gAsyncHead */

/* Block size of a new file object. */
s32 _Q24FMOD4File$gBufferSize[1] = {
#include "data_inc/_Q24FMOD4File$gBufferSize.inc"
};

/* Set while all four user file functions are installed. */
s32 _Q24FMOD4File$gUsesUserCallbacks[1] = {0}; /* _Q24FMOD4File$gUsesUserCallbacks */

/* Lock of the lists of sounds. */
DataAddress _Q24FMOD7SystemI$gSoundListCrit[1] = {0}; /* _Q24FMOD7SystemI$gSoundListCrit */

/* Head of the list of sample tables that several sounds share. */
SoundListNode _Q24FMOD8CodecFSB$gCacheHead[1] = {0}; /* _Q24FMOD8CodecFSB$gCacheHead */

DataAddress _Q24FMOD8UserFile$gCloseCallback[1] = {0}; /* _Q24FMOD8UserFile$gCloseCallback */

DataAddress _Q24FMOD8UserFile$gOpenCallback[1] = {0}; /* _Q24FMOD8UserFile$gOpenCallback */

DataAddress _Q24FMOD8UserFile$gReadCallback[1] = {0}; /* _Q24FMOD8UserFile$gReadCallback */

DataAddress _Q24FMOD8UserFile$gSeekCallback[1] = {0}; /* _Q24FMOD8UserFile$gSeekCallback */

VirtualEntry _vt$Q24FMOD10ChannelPS2[40] = {
#include "data_inc/_vt$Q24FMOD10ChannelPS2.inc"
};

VirtualEntry _vt$Q24FMOD10MemoryFile[11] = {
#include "data_inc/_vt$Q24FMOD10MemoryFile.inc"
};

VirtualEntry _vt$Q24FMOD11ChannelReal[40] = {
#include "data_inc/_vt$Q24FMOD11ChannelReal.inc"
};

VirtualEntry _vt$Q24FMOD12OutputPolled$Q24FMOD6Thread[4] = {
#include "data_inc/_vt$Q24FMOD12OutputPolled$Q24FMOD6Thread.inc"
};

VirtualEntry _vt$Q24FMOD13ChannelGroupI[5] = {
#include "data_inc/_vt$Q24FMOD13ChannelGroupI.inc"
};

VirtualEntry _vt$Q24FMOD13ChannelStream[40] = {
#include "data_inc/_vt$Q24FMOD13ChannelStream.inc"
};

VirtualEntry _vt$Q24FMOD14DSPConnectionI[4] = {
#include "data_inc/_vt$Q24FMOD14DSPConnectionI.inc"
};

VirtualEntry _vt$Q24FMOD14OutputEmulated[4] = {
#include "data_inc/_vt$Q24FMOD14OutputEmulated.inc"
};

VirtualEntry _vt$Q24FMOD15ChannelEmulated[39] = {
#include "data_inc/_vt$Q24FMOD15ChannelEmulated.inc"
};

VirtualEntry _vt$Q24FMOD17SpeakerLevelsPool[4] = {
#include "data_inc/_vt$Q24FMOD17SpeakerLevelsPool.inc"
};

VirtualEntry _vt$Q24FMOD19ChannelRealManual3D[39] = {
#include "data_inc/_vt$Q24FMOD19ChannelRealManual3D.inc"
};

VirtualEntry _vt$Q24FMOD4DSPI[24] = {
#include "data_inc/_vt$Q24FMOD4DSPI.inc"
};

VirtualEntry _vt$Q24FMOD4File[11] = {
#include "data_inc/_vt$Q24FMOD4File.inc"
};

VirtualEntry _vt$Q24FMOD5Codec[4] = {
#include "data_inc/_vt$Q24FMOD5Codec.inc"
};

VirtualEntry _vt$Q24FMOD6Output[4] = {
#include "data_inc/_vt$Q24FMOD6Output.inc"
};

VirtualEntry _vt$Q24FMOD6Plugin[3] = {
#include "data_inc/_vt$Q24FMOD6Plugin.inc"
};

VirtualEntry _vt$Q24FMOD6Sample[55] = {
#include "data_inc/_vt$Q24FMOD6Sample.inc"
};

VirtualEntry _vt$Q24FMOD6SoundI[52] = {
#include "data_inc/_vt$Q24FMOD6SoundI.inc"
};

VirtualEntry _vt$Q24FMOD6Stream[52] = {
#include "data_inc/_vt$Q24FMOD6Stream.inc"
};

VirtualEntry _vt$Q24FMOD6Thread[4] = {
#include "data_inc/_vt$Q24FMOD6Thread.inc"
};

VirtualEntry _vt$Q24FMOD7ReverbI[5] = {
#include "data_inc/_vt$Q24FMOD7ReverbI.inc"
};

VirtualEntry _vt$Q24FMOD7SystemI[4] = {
#include "data_inc/_vt$Q24FMOD7SystemI.inc"
};

VirtualEntry _vt$Q24FMOD8ChannelI[4] = {
#include "data_inc/_vt$Q24FMOD8ChannelI.inc"
};

VirtualEntry _vt$Q24FMOD8DiskFile[11] = {
#include "data_inc/_vt$Q24FMOD8DiskFile.inc"
};

VirtualEntry _vt$Q24FMOD8NullFile[11] = {
#include "data_inc/_vt$Q24FMOD8NullFile.inc"
};

VirtualEntry _vt$Q24FMOD8UserFile[11] = {
#include "data_inc/_vt$Q24FMOD8UserFile.inc"
};

VirtualEntry _vt$Q24FMOD9SamplePS2[55] = {
#include "data_inc/_vt$Q24FMOD9SamplePS2.inc"
};

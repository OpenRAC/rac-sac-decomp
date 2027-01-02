/* Semaphore of the wait for the vertical blank. */
s32 vblank_sema[1] = {
#include "data_inc/D_0019EF24.inc"
};

/* Names of the processor exceptions in the order of their cause codes. */
TextAddress exception_texts[13] = {
#include "data_inc/D_0019EF28.inc"
};

/* Kind of disc that the drive reported, asked for once. */
s32 disc_media_type[1] = {
#include "data_inc/D_0019EF5C.inc"
};

s32 fade_rectangle_x[1] = {0}; /* D_001AAE1C */

s32 fade_rectangle_y[1] = {0}; /* D_001AAE20 */

/* Module lookup traverses the chain from this pointer. */
DataAddress dll_list_head[1] = {
#include "data_inc/D_001CD7DC.inc"
};

/* State of the C library. */
u32 libc_state[187] = {
#include "data_inc/D_001CF5F8.inc"
};

/* Next state by current state and character class. */
s32 multibyte_jis_states[108] = {
#include "data_inc/D_001CF8E8.inc"
};

/* Action by current state and character class. */
s32 multibyte_jis_actions[108] = {
#include "data_inc/D_001CFA98.inc"
};

/* Digit characters indexed by the remainder after division by the radix. */
char itoa_digits[40] = {
#include "data_inc/D_001CFC50.inc"
};

/* Name of the locale of the character category. */
char setlocale_current_name[8] = {
#include "data_inc/D_001D00E8.inc"
};

/* Returned after the character category has been set. */
char setlocale_previous_name[8] = {
#include "data_inc/D_001D00F0.inc"
};

/* Set once the debug terminal has been opened. */
s32 tty_ready[1] = {0}; /* D_001D0108 */

/* Current end of the heap. */
ByteAddress sbrk_heap_end[1] = {
#include "data_inc/D_001D010C.inc"
};

/* Identifier returned after starting the library helper thread. */
s32 kernel_helper_thread[1] = {0}; /* D_001D0110 */

/* Index of the next character in the debug output buffer. */
s32 kernel_debug_buffer_index[1] = {0}; /* D_001D0114 */

/* Selects the extra interrupt packet on transfers after command initialization. */
s32 sif_dma_suspend_flag[1] = {0}; /* D_001D0118 */

/* Prevents repeated remote call initialization. */
s32 sif_rpc_initialized[1] = {0}; /* D_001D011C */

/* Selects the uncached file service reply buffer. */
s32 fs_reply_buffer_index[1] = {0}; /* D_001D01A0 */

/* Checked before issuing file service requests. */
s32 fs_initialized[1] = {0}; /* D_001D01A4 */

/* Selects the buffer index supplied by the file service reply. */
s32 fs_use_packet_buffer[1] = {0}; /* D_001D01A8 */

/* Semaphore acquired and released by the file service lock routines. */
s32 fs_lock_sema[1] = {
#include "data_inc/D_001D01AC.inc"
};

/* Protects file slot allocation and lookup. */
s32 fs_slot_sema[1] = {
#include "data_inc/D_001D01B0.inc"
};

/* Guards request queue updates during file operations. */
s32 fs_queue_sema[1] = {
#include "data_inc/D_001D01B4.inc"
};

/* Alternate signature pointer for file server version checks. */
TextAddress fs_alternate_signature[1] = {
#include "data_inc/D_001D01B8.inc"
};

/* Checked before connecting to the module service. */
s32 module_service_bind_state[1] = {
#include "data_inc/D_001D01C0.inc"
};

/* Alternate signature pointer for module service version checks. */
TextAddress module_alternate_signature[1] = {
#include "data_inc/D_001D01C4.inc"
};

/* Address derived from the positions of two system call handlers. */
DataAddress kernel_syscall_table[2] = {0}; /* D_001D01C8 */

/* System calls installed while locating the kernel call table. */
KernelCallEntry kernel_probe_calls[2] = {
#include "data_inc/D_001D01D0.inc"
};

/* Bytes copied to kernel memory by program execution setup. */
u8 exec_kernel_image[1960] = {
#include "data_inc/D_001D01E8.inc"
};

/* System call installed while copying program arguments. */
KernelCallEntry exec_argument_call[1] = {
#include "data_inc/D_001D09A8.inc"
};

/* Code that the alarm service copies into kernel memory. */
u8 alarm_kernel_image[1856] = {
#include "data_inc/D_001D09B0.inc"
};

/* Second block copied by alarm initialization. */
u8 alarm_aux_image[40] = {
#include "data_inc/D_001D10F0.inc"
};

/* System call slots and handlers used by alarm setup. */
KernelCallEntry alarm_kernel_calls[8] = {
#include "data_inc/D_001D1118.inc"
};

/* Counts of the timer service and its free list. */
TimerService timer_service[1] = {
#include "data_inc/D_001D1158.inc"
};

/* Pointer to the table walked on reboot notification. */
DataAddress sif_reboot_notify_table[1] = {0}; /* D_001D1180 */

/* Number of entries read by the reboot notification handler. */
s32 sif_reboot_notify_count[1] = {0}; /* D_001D1184 */

/* Startup copies the translation buffer extension as a single range. */
u8 tlb_extension[816] = {
#include "data_inc/D_001D1188.inc"
};

/* System call slots and handlers used by address translation setup. */
KernelCallEntry tlb_calls[8] = {
#include "data_inc/D_001D1508.inc"
};

/* Kernel entries, default entries and extended entries of the address translation. */
TlbEntry tlb_entries[39] = {
#include "data_inc/D_001D1548.inc"
};

char dll_initialize_error_message[40] = {
#include "data_inc/D_001FAC00.inc"
};

char vblank_sema_name[8] = {
#include "data_inc/D_001FAC28.inc"
};

char interrupt_exception_text[16] = {
#include "data_inc/D_001FACD8.inc"
};

char tlb_modified_exception_text[32] = {
#include "data_inc/D_001FACE8.inc"
};

char tlb_load_exception_text[48] = {
#include "data_inc/D_001FAD08.inc"
};

char tlb_store_exception_text[24] = {
#include "data_inc/D_001FAD38.inc"
};

char address_load_exception_text[56] = {
#include "data_inc/D_001FAD50.inc"
};

char address_store_exception_text[32] = {
#include "data_inc/D_001FAD88.inc"
};

char bus_data_exception_text[56] = {
#include "data_inc/D_001FADA8.inc"
};

char syscall_exception_text[24] = {
#include "data_inc/D_001FADE0.inc"
};

char breakpoint_exception_text[24] = {
#include "data_inc/D_001FADF8.inc"
};

char reserved_instruction_exception_text[32] = {
#include "data_inc/D_001FAE10.inc"
};

char coprocessor_exception_text[32] = {
#include "data_inc/D_001FAE30.inc"
};

char overflow_exception_text[32] = {
#include "data_inc/D_001FAE50.inc"
};

char trap_exception_text[16] = {
#include "data_inc/D_001FAE70.inc"
};

char disc_media_type_error_format[80] = {
#include "data_inc/D_001FAF18.inc"
};

char mcp_trans_base_type_name[24] = {
#include "data_inc/D_001FB5D8.inc"
};

char thread_delete_error_message[24] = {
#include "data_inc/D_001FB608.inc"
};

char dll_unload_error_message[32] = {
#include "data_inc/D_001FB620.inc"
};

char thread_start_error_message[40] = {
#include "data_inc/D_001FB680.inc"
};

char game_thread_create_error_message[40] = {
#include "data_inc/D_001FB6A8.inc"
};

char launch_thread_create_error_message[40] = {
#include "data_inc/D_001FB6D0.inc"
};

char launch_heap_size_format[16] = {
#include "data_inc/D_001FB6F8.inc"
};

char launch_module_format[40] = {
#include "data_inc/D_001FB708.inc"
};

char launch_module_error_format[24] = {
#include "data_inc/D_001FB730.inc"
};

char ship_trans_type_name[16] = {
#include "data_inc/D_001FB7B0.inc"
};

char texture_wad_missing_message[40] = {
#include "data_inc/D_001FB938.inc"
};

char texture_memory_missing_message[32] = {
#include "data_inc/D_001FB960.inc"
};

/* Text compared with the common frame augmentation before reading alignment. */
char unwind_basic_augmentation[8] = {0}; /* D_001FBAF0 */

/* Marks a frame augmentation carrying an exception table pointer. */
char unwind_table_augmentation[8] = {
#include "data_inc/D_001FBAF8.inc"
};

char void_type_name[8] = {
#include "data_inc/D_001FBBD0.inc"
};

char long_long_type_name[8] = {
#include "data_inc/D_001FBBD8.inc"
};

char long_type_name[8] = {
#include "data_inc/D_001FBBE0.inc"
};

char int_type_name[8] = {
#include "data_inc/D_001FBBE8.inc"
};

char short_type_name[8] = {
#include "data_inc/D_001FBBF0.inc"
};

char bool_type_name[8] = {
#include "data_inc/D_001FBBF8.inc"
};

char char_type_name[8] = {
#include "data_inc/D_001FBC00.inc"
};

char wide_char_type_name[8] = {
#include "data_inc/D_001FBC08.inc"
};

char double_type_name[8] = {
#include "data_inc/D_001FBC18.inc"
};

char float_type_name[8] = {
#include "data_inc/D_001FBC20.inc"
};

char unsigned_int_type_name[8] = {
#include "data_inc/D_001FBC28.inc"
};

char unsigned_long_type_name[8] = {
#include "data_inc/D_001FBC30.inc"
};

char unsigned_long_long_type_name[8] = {
#include "data_inc/D_001FBC38.inc"
};

char unsigned_short_type_name[8] = {
#include "data_inc/D_001FBC40.inc"
};

char unsigned_char_type_name[8] = {
#include "data_inc/D_001FBC48.inc"
};

char signed_char_type_name[8] = {
#include "data_inc/D_001FBC50.inc"
};

/* Reports the loaded module and its table entry. */
char sn_dll_loaded_format[40] = {
#include "data_inc/D_002037A8.inc"
};

/* Reports the unloaded module. */
char sn_dll_unloaded_format[32] = {
#include "data_inc/D_002037D0.inc"
};

/* Packet tag of the registers that describe an image transfer. */
u64 image_transfer_tag[3] = {
#include "data_inc/D_002038F8.inc"
};

/* Function name in the record of a mathematics error. */
char logf_error_name[8] = {
#include "data_inc/D_00203940.inc"
};

/* Double returned by the error handling for zero. */
u64 logf_overflow_value[1] = {
#include "data_inc/D_00203948.inc"
};

/* The logarithm of two in two parts, a scale and the coefficients of the polynomial. */
f32 logf_constants[11] = {
#include "data_inc/D_00203CAC.inc"
};

/* Negative infinity returned for zero. */
u32 logf_zero_result[2] = {
#include "data_inc/D_00203CD8.inc"
};

/* Double precision offsets added and removed according to the input sign. */
u64 rint_rounding_offsets[2] = {
#include "data_inc/D_00204368.inc"
};

/* Coefficients of the polynomial, then the constants of the next functions. */
AtanfConstants atanf_constants[1] = {
#include "data_inc/D_002043C8.inc"
};

/* Days of each month. */
u8 month_lengths[16] = {
#include "data_inc/D_00204508.inc"
};

/* Marks the start of a disc read request. */
char cd_read_start_message[24] = {
#include "data_inc/D_00204748.inc"
};

/* Marks successful submission of a disc read. */
char cd_read_end_message[16] = {
#include "data_inc/D_00204760.inc"
};

/* Printed by the stand in for a function that this library version lacks. */
char cd_change_system_error_message[40] = {
#include "data_inc/D_00204770.inc"
};

char puts_line_end[8] = {
#include "data_inc/D_002048A8.inc"
};

/* Number base to use for each base given in the format. */
s16 scanf_base_fix[24] = {
#include "data_inc/D_002048B0.inc"
};

/* Locale name compared by the multibyte reader. */
char multibyte_sjis_name[8] = {
#include "data_inc/D_00204D20.inc"
};

/* Locale name compared by the multibyte reader. */
char multibyte_eucjp_name[8] = {
#include "data_inc/D_00204D28.inc"
};

/* Locale name compared by the multibyte reader. */
char multibyte_jis_name[16] = {
#include "data_inc/D_00204D30.inc"
};

char double_negative_infinity_text[8] = {
#include "data_inc/D_00204E20.inc"
};

char double_infinity_text[8] = {
#include "data_inc/D_00204E28.inc"
};

char double_not_a_number_text[16] = {
#include "data_inc/D_00204E30.inc"
};

/* Texts and numbers of the default locale. */
LocaleRecord libc_locale[1] = {
#include "data_inc/D_002052B0.inc"
};

/* The empty text and the decimal point of the locale record. */
char libc_locale_texts[16] = {
#include "data_inc/D_002052E0.inc"
};

char setlocale_plain_name[8] = {
#include "data_inc/D_002052F0.inc"
};

char setlocale_jis_name[8] = {
#include "data_inc/D_002052F8.inc"
};

char setlocale_eucjp_name[8] = {
#include "data_inc/D_00205300.inc"
};

char setlocale_sjis_name[8] = {
#include "data_inc/D_00205308.inc"
};

/* Double added to the input before rounding down. */
u64 sn_floor_inexact_operand[1] = {
#include "data_inc/D_00205318.inc"
};

/* The two signed zeros of the remainder. */
u64 sn_fmod_signed_zeros[2] = {
#include "data_inc/D_00205328.inc"
};

/* Constants of the logarithm. */
u64 sn_log_constants[11] = {
#include "data_inc/D_00205338.inc"
};

/* Starts with the double returned for zero input to the natural logarithm. */
u64 sn_log_zero_result[4] = {
#include "data_inc/D_00205390.inc"
};

/* Double returned for zero input to the common logarithm. */
u64 sn_decimal_log_zero_result[1] = {
#include "data_inc/D_002053B0.inc"
};

/* Clamp generation uses separate input and output shifts for each channel. */
YuvChannelShift RGBshift[6] = {0}; /* RGBshift */

/* Blitting advances destination and input plane pointers in the leading state. */
YuvBlitState S[1] = {0}; /* S */

/* System call slots and handlers used during program execution setup. */
KernelCallEntry SysExecPS2Entry[3] = {
#include "data_inc/SysExecPS2Entry.inc"
};

/* Counts and tables of the address translation entries. */
TlbInfo TLBInfo[1] = {
#include "data_inc/TLBInfo.inc"
};

u32 __SN_Libsn_version[3] = {
#include "data_inc/__SN_Libsn_version.inc"
};

/* Byte limit for decoding a multibyte format character. */
s32 __mb_cur_max[2] = {
#include "data_inc/__mb_cur_max.inc"
};

char __ps2_klibinfo__[16] = {
#include "data_inc/__ps2_klibinfo__.inc"
};

/* Secondary semaphore created during runtime startup. */
s32 __sce_eh_sema_id[1] = {0}; /* __sce_eh_sema_id */

/* Semaphore held by the outermost allocator lock. */
s32 __sce_sema_id[1] = {0}; /* __sce_sema_id */

s32 __snIsDebuggerRunning[1] = {0}; /* __snIsDebuggerRunning */

/* Classes of the characters; the first entry is for the end of a file. */
u8 _ctype_[272] = {
#include "data_inc/_ctype_.inc"
};

/* Points to the current C library state including the error stream. */
DataAddress _impure_ptr[1] = {
#include "data_inc/_impure_ptr.inc"
};

/* Debug functions indexed by the exception number. */
DataAddress _kDebugHandler[16] = {0}; /* _kDebugHandler */

/* Pointer to the staging area for the program path and arguments. */
DataAddress _kExecArg[2] = {0}; /* _kExecArg */

/* Function that handles a missing address translation. */
DataAddress _kTLBRefillHandler[2] = {0}; /* _kTLBRefillHandler */

/* Request semaphore identifiers indexed by file service queue slot. */
s32 _sceFs_q[32] = {
#include "data_inc/_sceFs_q.inc"
};

/* The packed pixel loop indexes this table by blue contribution plus luma. */
IntegerAddress clamp_b[1] = {0}; /* clamp_b */

/* The packed pixel loop indexes this table by green contribution plus luma. */
IntegerAddress clamp_g[1] = {0}; /* clamp_g */

/* The packed pixel loop indexes this table by red contribution plus luma. */
IntegerAddress clamp_r[1] = {0}; /* clamp_r */

/* A luma sample selects a row indexed by channel contributions. */
YuvRowPointer clamp_ytable[1] = {0}; /* clamp_ytable */

/* Conversion setup allocates this clamp table and cleanup frees it. */
IntegerAddress clamptable[3] = {0}; /* clamptable */

/* Color table of the load icon. */
LoadingTexture fLoadIcon1PalDmaInf[1] = {
#include "data_inc/fLoadIcon1PalDmaInf.inc"
};

/* Colors of the picture of the load icon. */
u32 fLoadIcon1PalDmaPacket[16] = {
#include "data_inc/fLoadIcon1PalDmaPacket.inc"
};

/* Picture of the turning load icon. */
LoadingTexture fLoadIcon1TxrDmaInf[1] = {
#include "data_inc/fLoadIcon1TxrDmaInf.inc"
};

/* Pixels of the picture of the load icon. */
u32 fLoadIcon1TxrDmaPacket[512] = {
#include "data_inc/fLoadIcon1TxrDmaPacket.inc"
};

/* Vertex packet of the ship. */
u32 fShip1DmaPacket[3996] = {
#include "data_inc/fShip1DmaPacket.inc"
};

/* Length of the vertex packet of the ship in quadwords. */
u32 fShip1DmaSizeQ[4] = {
#include "data_inc/fShip1DmaSizeQ.inc"
};

/* Color table of the ship. */
LoadingTexture fShip1PalDmaInf[1] = {
#include "data_inc/fShip1PalDmaInf.inc"
};

/* Colors of the picture of the ship. */
u32 fShip1PalDmaPacket[256] = {
#include "data_inc/fShip1PalDmaPacket.inc"
};

/* Picture of the ship. */
LoadingTexture fShip1TxrDmaInf[1] = {
#include "data_inc/fShip1TxrDmaInf.inc"
};

/* Pixels of the picture of the ship. */
u32 fShip1TxrDmaPacket[1024] = {
#include "data_inc/fShip1TxrDmaPacket.inc"
};

/* Vertex packet of the stars. */
u32 fStars1DmaPacket[1728] = {
#include "data_inc/fStars1DmaPacket.inc"
};

/* Length of the vertex packet of the stars in quadwords. */
u32 fStars1DmaSizeQ[4] = {
#include "data_inc/fStars1DmaSizeQ.inc"
};

/* Color table of the stars. */
LoadingTexture fStars1PalDmaInf[1] = {
#include "data_inc/fStars1PalDmaInf.inc"
};

/* Colors of the picture of the stars. */
u32 fStars1PalDmaPacket[256] = {
#include "data_inc/fStars1PalDmaPacket.inc"
};

/* Picture of the stars. */
LoadingTexture fStars1TxrDmaInf[1] = {
#include "data_inc/fStars1TxrDmaInf.inc"
};

/* Pixels of the picture of the stars. */
u8 fStars1TxrDmaPacket[16384] = {
#include "data_inc/fStars1TxrDmaPacket.inc"
};

/* Lock handed out on request instead of one in new memory. */
SoundLock gMemoryCrit[1] = {0}; /* gMemoryCrit */

/* Thread that opens sounds in the background. */
s32 gPS2AsyncThreadID[1] = {0}; /* gPS2AsyncThreadID */

/* Bytes that the memory count adds for each lock. */
s32 gSizeofCriticalSection[1] = {
#include "data_inc/gSizeofCriticalSection.inc"
};

/* Bytes that the memory count adds for each semaphore. */
s32 gSizeofSemaphore[1] = {
#include "data_inc/gSizeofSemaphore.inc"
};

/* Heap block that receives the level module. */
DataAddress g_Buffer[1] = {0}; /* g_Buffer */

/* Level module that is loaded. */
DataAddress g_DllBuffer[1] = {0}; /* g_DllBuffer */

/* Thread that loads the module or runs the level. */
s32 g_GameLoadThread[1] = {0}; /* g_GameLoadThread */

/* First free address behind the loaded module. */
DataAddress g_HeapBuffer[1] = {0}; /* g_HeapBuffer */

/* Memory left behind the loaded module. */
s32 g_HeapSize[1] = {0}; /* g_HeapSize */

/* Cleared when the loading thread starts. */
s32 g_LevelLauncherState[2] = {0}; /* g_LevelLauncherState */

/* Level whose module the loading thread opens. */
s32 g_LevelToLaunch[1] = {
#include "data_inc/g_LevelToLaunch.inc"
};

/* The main loop runs while this is set. */
s32 g_MainThreadOn[1] = {
#include "data_inc/g_MainThreadOn.inc"
};

u32 g_TEXMGR_LastTex[1] = {
#include "data_inc/g_TEXMGR_LastTex.inc"
};

/* Number of registered textures. */
s32 g_TEXMGR_NextTexture[1] = {0}; /* g_TEXMGR_NextTexture */

/* Size of the heap block that receives the level module. */
s32 g_TotalHeapSize[1] = {0}; /* g_TotalHeapSize */

u32 g_bLaunchedByGame[1] = {0}; /* g_bLaunchedByGame */

/* Current state returned by the state query. */
s32 g_mcpState[1] = {0}; /* g_mcpState */

s32 g_nListOffset[3] = {0}; /* g_nListOffset */

/* Transition object whose methods run each frame. */
DataAddress g_pActiveTransition[2] = {0}; /* g_pActiveTransition */

/* Requested state waiting to replace the current state. */
s32 g_queuedState[1] = {
#include "data_inc/g_queuedState.inc"
};

/* Step of the current level transition. */
s32 g_substate[1] = {0}; /* g_substate */

/* Selects the kind of transition that the frame function expects. */
s32 g_transMode[1] = {0}; /* g_transMode */

/* Loaded file with the data of the level transitions. */
DataAddress gpTransWad[1] = {0}; /* gpTransWad */

/* Selects the notification path on module load and unload. */
s32 notify[1] = {0}; /* notify */

/* Pixel order for each video block pattern. */
u8 patterns[1024] = {
#include "data_inc/patterns.inc"
};

u32 patternsalign[8] = {0}; /* patternsalign */

u8 pmemb16[8] = {
#include "data_inc/pmemb16.inc"
};

u8 pmemb80[8] = {
#include "data_inc/pmemb80.inc"
};

u16 pmemw0[4] = {0}; /* pmemw0 */

u16 pmemw0080[8] = {
#include "data_inc/pmemw0080.inc"
};

u16 pmemw16[4] = {
#include "data_inc/pmemw16.inc"
};

u16 pmemw7F00[4] = {
#include "data_inc/pmemw7F00.inc"
};

u16 pmemw7F00m[4] = {
#include "data_inc/pmemw7F00m.inc"
};

u16 pmemwRGB[4] = {
#include "data_inc/pmemwRGB.inc"
};

u16 pmemwYScale[4] = {
#include "data_inc/pmemwYScale_f8218e3d.inc"
};

u16 pmemwYscale[4] = {
#include "data_inc/pmemwYscale_322b7a4c.inc"
};

u16 pmemwYscalem[4] = {
#include "data_inc/pmemwYscalem.inc"
};

/* Sound file played during a level transition. */
u8 strans01_data[16084] = {
#include "data_inc/strans01_data.inc"
};

/* Luma samples index this conversion table. */
IntegerAddress ytable[1] = {0}; /* ytable */

/* Order of the coefficients of a transform block. */
u8 zigzag[64] = {
#include "data_inc/zigzag.inc"
};

u32 zigzagalign[8] = {0}; /* zigzagalign */

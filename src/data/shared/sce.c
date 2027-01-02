/* Setup codes of the second vector interface. */
u32 graphics_path_setup[8] = {
#include "data_inc/D_FE_0010A7D0.inc"
};

/* Interlace, output mode and field mode. */
GraphicsParameters gs_parameters[1] = {
#include "data_inc/D_L01_002805D0.inc"
};

/* Packet that opens the graphics path again. */
u32 gs_store_image_restore_tag[4] = {
#include "data_inc/D_L01_002805E0.inc"
};

u32 pad_initialized[1] = {0}; /* D_L01_00280638 */

/* Lets the controller library print its state. */
s32 pad_diagnostics[1] = {
#include "data_inc/D_L01_0028063C.inc"
};

CallbackAddress pad_dma_callback[1] = {0}; /* D_L01_00280640 */

u32 pad_flush_rate[1] = {0}; /* D_L01_00280644 */

TextAddress pad_state_names[8] = {
#include "data_inc/D_L01_00280648.inc"
};

TextAddress pad_request_state_names[4] = {
#include "data_inc/D_L01_00280668.inc"
};

/* Identifier and version of the packet library, twice. */
char packet_library_identifier[16] = {
#include "data_inc/D_L01_00280678.inc"
};

char packet_library_second_identifier[24] = {
#include "data_inc/D_L01_00280688.inc"
};

/* Identifier and version of the library. */
char vu0_library_identifier[16] = {
#include "data_inc/D_L01_002806A0.inc"
};

/* Factors of the series for the sine. */
f32 vu0_sine_coefficients[4] = {
#include "data_inc/D_L01_002806B0.inc"
};

/* Packets that reset the unit. */
u32 vpu0_reset_tags[8] = {
#include "data_inc/D_L01_002806C0.inc"
};

char memory_card_library_identifier[16] = {
#include "data_inc/D_L01_002806E0.inc"
};

s32 mc_pending_command[1] = {0}; /* D_L01_002806F0 */

s32 mc_command_sema[1] = {
#include "data_inc/D_L01_002806F4.inc"
};

s32 mc_sync_sema[1] = {
#include "data_inc/D_L01_002806F8.inc"
};

s32 mc_worker_thread[1] = {
#include "data_inc/D_L01_002806FC.inc"
};

/* Parity bits of each value of a byte. */
u8 ecc_byte_parity[256] = {
#include "data_inc/D_L01_00280700.inc"
};

/* Identifier and version of the library. */
char cdvd_library_identifier[16] = {
#include "data_inc/D_L01_00280800.inc"
};

s32 cd_callback_thread_present[1] = {0}; /* D_L01_00280814 */

/* Caller of the last system command. */
s32 cd_last_scmd[1] = {0}; /* D_L01_00280818 */

/* Caller of the last drive command. */
s32 cd_last_ncmd[1] = {0}; /* D_L01_0028081C */

s32 cd_callback_sema[1] = {
#include "data_inc/D_L01_00280820.inc"
};

s32 cd_poweroff_callback_blocked[1] = {0}; /* D_L01_00280824 */

/* Negative until the service is bound. */
s32 cd_ncmd_bind_state[1] = {
#include "data_inc/D_L01_0028083C.inc"
};

/* Negative until the handler is installed. */
s32 cd_command_handler_state[1] = {
#include "data_inc/D_L01_00280848.inc"
};

/* Negative until the service is bound. */
s32 cd_search_bind_state[1] = {
#include "data_inc/D_L01_0028084C.inc"
};

/* Negative until the service is bound. */
s32 cd_ready_bind_state[1] = {
#include "data_inc/D_L01_00280850.inc"
};

/* Negative until the service is bound. */
s32 cd_scmd_bind_state[1] = {
#include "data_inc/D_L01_00280854.inc"
};

/* Negative until the service is bound. */
s32 cd_init_client_state[1] = {
#include "data_inc/D_L01_00280858.inc"
};

s32 cd_init_count[1] = {0}; /* D_L01_0028085C */

u32 D_L01_00281A10[268] = {0}; /* D_L01_00281A10 */

s32 module_cd_mmode_command[1] = {
#include "data_inc/D_L01_002823A8.inc"
};

s32 module_cd_mmode_send_size[1] = {
#include "data_inc/D_L01_002823AC.inc"
};

s32 module_cd_mmode_reply_size[2] = {
#include "data_inc/D_L01_002823B0.inc"
};

char scf_library_identifier[16] = {
#include "data_inc/D_L01_002823B8.inc"
};

/* Console settings that replace the real ones on a development unit. */
ConsoleSettings module_scf_stored_settings[1] = {
#include "data_inc/D_L01_002823C8.inc"
};

char gs_image_too_big_text[48] = {
#include "data_inc/D_L01_002D42E0.inc"
};

/* Jump table of a switch. */
u32 switch_sce_gs_set_def_load_image[60] = {
#include "data_inc/D_L01_002D4310.inc"
};

char gs_load_image_timeout_text[64] = {
#include "data_inc/D_L01_002D4400.inc"
};

char gs_store_image_timeout_text[56] = {
#include "data_inc/D_L01_002D4440.inc"
};

char gs_store_image_gs_timeout_text[48] = {
#include "data_inc/D_L01_002D4478.inc"
};

char gs_store_image_transfer_timeout_text[64] = {
#include "data_inc/D_L01_002D44A8.inc"
};

char gs_store_image_data_timeout_text[56] = {
#include "data_inc/D_L01_002D44E8.inc"
};

/* Jump table of a switch. */
u32 switch_sce_gs_exec_store_image[60] = {
#include "data_inc/D_L01_002D4520.inc"
};

char rom_version_path[16] = {
#include "data_inc/D_L01_002D4610.inc"
};

char unsupported_display_mode_format[56] = {
#include "data_inc/D_L01_002D4620.inc"
};

char draw_environment_timeout_text[48] = {
#include "data_inc/D_L01_002D4658.inc"
};

char dma_timeout_message[24] = {
#include "data_inc/D_L01_002D4688.inc"
};

/* Whether a reset clears the channel. */
s32 dma_channels_used[10] = {
#include "data_inc/D_L01_002D46A0.inc"
};

/* Stall source bits of the control register by setting. */
u8 dma_sts_bits[16] = {
#include "data_inc/D_L01_002D46C8.inc"
};

/* Stall drain bits of the control register by setting. */
u8 dma_std_bits[16] = {
#include "data_inc/D_L01_002D46D8.inc"
};

/* Memory drain bits of the control register by setting. */
u8 dma_mfd_bits[24] = {
#include "data_inc/D_L01_002D46E8.inc"
};

/* Jump table of a switch. */
u32 switch_sce_dev_vu0_pause[6] = {
#include "data_inc/D_L01_002D4700.inc"
};

char pad_library_version_mismatch_text[40] = {
#include "data_inc/D_L01_002D4718.inc"
};

char pad_library_versions_format[40] = {
#include "data_inc/D_L01_002D4740.inc"
};

char pad_library_transfer_failure_text[32] = {
#include "data_inc/D_L01_002D4768.inc"
};

char pad_library_buffer_alignment_format[48] = {
#include "data_inc/D_L01_002D4788.inc"
};

char pad_library_port_already_open_format[48] = {
#include "data_inc/D_L01_002D47B8.inc"
};

char pad_state_name_7[8] = {
#include "data_inc/D_L01_002D47E8.inc"
};

char pad_state_name_6[8] = {
#include "data_inc/D_L01_002D47F0.inc"
};

char pad_state_name_5[8] = {
#include "data_inc/D_L01_002D47F8.inc"
};

char pad_state_name_2[16] = {
#include "data_inc/D_L01_002D4800.inc"
};

/* An empty state name, also that of a state out of range. */
char pad_empty_state_name[8] = {0}; /* D_L01_002D4810 */

char pad_state_name_0[16] = {
#include "data_inc/D_L01_002D4818.inc"
};

char pad_request_state_name_2[8] = {
#include "data_inc/D_L01_002D4828.inc"
};

char pad_request_state_name_1[8] = {
#include "data_inc/D_L01_002D4830.inc"
};

char pad_request_state_name_0[16] = {
#include "data_inc/D_L01_002D4838.inc"
};

/* Tag of the registers that start an image transfer. */
GifPacketTag gif_image_register_tag[1] = {
#include "data_inc/D_L01_002D4848.inc"
};

/* Tag of the registers that start an image transfer. */
GifPacketTag vif_image_register_tag[1] = {
#include "data_inc/D_L01_002D4858.inc"
};

char mc_command_sema_name[16] = {
#include "data_inc/D_L01_002D53A8.inc"
};

char mc_timer_sema_name[24] = {
#include "data_inc/D_L01_002D53B8.inc"
};

char mc_bind_error[24] = {
#include "data_inc/D_L01_002D53D0.inc"
};

char mc_bind_timeout[32] = {
#include "data_inc/D_L01_002D53E8.inc"
};

char mc_server_version_error[40] = {
#include "data_inc/D_L01_002D5408.inc"
};

char mc_manager_version_error[40] = {
#include "data_inc/D_L01_002D5430.inc"
};

char mc_new_card_rpc_error[32] = {
#include "data_inc/D_L01_002D5458.inc"
};

char mc_thread_name[24] = {
#include "data_inc/D_L01_002D5478.inc"
};

char cd_callback_format[40] = {
#include "data_inc/D_L01_002D5490.inc"
};

char cd_callback_thread_name[24] = {
#include "data_inc/D_L01_002D54B8.inc"
};

char cd_ncmd_sema_name[16] = {
#include "data_inc/D_L01_002D54D0.inc"
};

char cd_scmd_sema_name[16] = {
#include "data_inc/D_L01_002D54E0.inc"
};

char cd_rcmd_sema_name[16] = {
#include "data_inc/D_L01_002D54F0.inc"
};

char cd_callback_sema_name[24] = {
#include "data_inc/D_L01_002D5500.inc"
};

char cd_search_bind_error[32] = {
#include "data_inc/D_L01_002D5518.inc"
};

char cd_search_command_format[24] = {
#include "data_inc/D_L01_002D5538.inc"
};

char cd_search_name_format[16] = {
#include "data_inc/D_L01_002D5550.inc"
};

char cd_search_size_format[16] = {
#include "data_inc/D_L01_002D5560.inc"
};

char cd_search_location_format[24] = {
#include "data_inc/D_L01_002D5570.inc"
};

char cd_ncmd_busy_format[40] = {
#include "data_inc/D_L01_002D5588.inc"
};

char cd_ncmd_bind_error[24] = {
#include "data_inc/D_L01_002D55B0.inc"
};

char cd_sync_message[16] = {
#include "data_inc/D_L01_002D55C8.inc"
};

char cd_sync_special_message[16] = {
#include "data_inc/D_L01_002D55D8.inc"
};

char cd_scmd_busy_format[40] = {
#include "data_inc/D_L01_002D55E8.inc"
};

char cd_scmd_bind_error[24] = {
#include "data_inc/D_L01_002D5610.inc"
};

char cd_init_bind_error_format[32] = {
#include "data_inc/D_L01_002D5628.inc"
};

char cd_shutdown_message[16] = {
#include "data_inc/D_L01_002D5648.inc"
};

char cd_old_ready_message[24] = {
#include "data_inc/D_L01_002D5658.inc"
};

char cd_ready_bind_error[32] = {
#include "data_inc/D_L01_002D5670.inc"
};

char cd_ready_end_message[24] = {
#include "data_inc/D_L01_002D5690.inc"
};

char cd_ready_start_message[24] = {
#include "data_inc/D_L01_002D56A8.inc"
};

char cd_change_system_error[40] = {
#include "data_inc/D_L01_002D56C0.inc"
};

/* Zeros before the name and version of the disc library. */
u32 D_L02_00223F90[SIZE_D_L02_00223F90] = {0}; /* D_L02_00223F90 */

u32 D_L05_00214470[SIZE_D_L05_00214470] = {0}; /* D_L05_00214470 */

u32 D_L08_00201320[SIZE_D_L08_00201320] = {0}; /* D_L08_00201320 */

s32 SCE_CD_debug[1] = {0}; /* SCE_CD_debug */

s32 _sceCd_CdInit_ON[1] = {0}; /* _sceCd_CdInit_ON */

s32 _sceCd_Read_cur_pos[4] = {0}; /* _sceCd_Read_cur_pos */

s32 _sceCd_c_cb_sem[1] = {0}; /* _sceCd_c_cb_sem */

DiscNormalClientStorage _sceCd_cd_ncmd[1] = {0}; /* _sceCd_cd_ncmd */

DiscCommandClient _sceCd_cd_scmd[1] = {0}; /* _sceCd_cd_scmd */

s32 _sceCd_ee_read_mode[1] = {0}; /* _sceCd_ee_read_mode */

s32 _sceCd_ncmd_semid[1] = {
#include "data_inc/_sceCd_ncmd_semid.inc"
};

s32 _sceCd_ncmdrdata[32] = {0}; /* _sceCd_ncmdrdata */

DiscReadStorage _sceCd_ncmdsdata[1] = {0}; /* _sceCd_ncmdsdata */

s32 _sceCd_old_module[1] = {
#include "data_inc/_sceCd_old_module.inc"
};

s32 _sceCd_rcmd_semid[1] = {
#include "data_inc/_sceCd_rcmd_semid.inc"
};

s32 _sceCd_rcmdrdata[64] = {0}; /* _sceCd_rcmdrdata */

u8 _sceCd_rd_intr_data[192] = {0}; /* _sceCd_rd_intr_data */

s32 _sceCd_scmd_semid[1] = {
#include "data_inc/_sceCd_scmd_semid.inc"
};

s32 _sceCd_scmdrdata[4] = {0}; /* _sceCd_scmdrdata */

s32 _sceCd_scmdsdata[272] = {0}; /* _sceCd_scmdsdata */

s32 sceCdCbfunc_num[1] = {0}; /* sceCdCbfunc_num */

s32 sceCdCbfunc_number[1] = {0}; /* sceCdCbfunc_number */

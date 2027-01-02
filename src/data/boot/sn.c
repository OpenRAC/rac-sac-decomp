/* Exception frame records of one object file. */
u32 boot_frame_records_0[18] = {
#include "data_inc/D_001B1AC4.inc"
};

/* Exception handlers call this function to obtain their current context. */
CallbackAddress boot_exception_context_getter[1] = {
#include "data_inc/D_001B1E94.inc"
};

/* Function that ends the program when an exception finds no handler. */
CallbackAddress boot_terminate_handler[1] = {
#include "data_inc/D_001B2488.inc"
};

/* Written when the pushback buffer is full. */
char ungetc_full_message[72] = {
#include "data_inc/D_002053C0.inc"
};

/* Factors used for the low bits of the power of five. */
s32 mprec_small_powers_of_five[4] = {
#include "data_inc/D_00205408.inc"
};

/* Printed for an unknown request to the helper thread. */
char kernel_helper_error_message[40] = {
#include "data_inc/D_00205530.inc"
};

/* Name shared by the helper semaphore and thread. */
char kernel_helper_name[24] = {
#include "data_inc/D_00205558.inc"
};

char delay_thread_sema_name[24] = {
#include "data_inc/D_00205570.inc"
};

char tty_packet_size_message[40] = {
#include "data_inc/D_00205588.inc"
};

char tty_receive_error_message[24] = {
#include "data_inc/D_002055B0.inc"
};

char tty_send_error_format[24] = {
#include "data_inc/D_002055C8.inc"
};

char tty_send_length_format[32] = {
#include "data_inc/D_002055E0.inc"
};

char kernel_float_fraction_format[8] = {
#include "data_inc/D_00205600.inc"
};

char kernel_float_exponent_format[8] = {
#include "data_inc/D_00205608.inc"
};

char kernel_float_negative_exponent_format[8] = {
#include "data_inc/D_00205610.inc"
};

/* Values below this double are scaled up first. */
u64 kernel_float_lower_limit[1] = {
#include "data_inc/D_00205618.inc"
};

/* Scaling up ends at this double. */
u64 kernel_float_loop_limit[1] = {
#include "data_inc/D_00205620.inc"
};

/* Double that turns the fraction into its digits. */
u64 kernel_float_digit_scale[1] = {
#include "data_inc/D_00205628.inc"
};

char kernel_printf_lower_digits[24] = {
#include "data_inc/D_00205630.inc"
};

char kernel_printf_upper_digits[24] = {
#include "data_inc/D_00205648.inc"
};

/* Jump table of a switch. */
u32 D_00205660[89] = {
#include "data_inc/D_00205660.inc"
};

/* Filler before the aligned packet that follows. */
u32 D_002057C4[15] = {0}; /* D_002057C4 */

/* Command packet appended to a transfer list. */
u32 sif_interrupt_packet[4] = {
#include "data_inc/D_00205800.inc"
};

/* Semaphore name used when copying memory of the other processor. */
char sif_remote_read_sema_name[16] = {
#include "data_inc/D_00205810.inc"
};

/* Semaphore name used when binding a remote service. */
char sif_bind_sema_name[16] = {
#include "data_inc/D_00205820.inc"
};

/* Semaphore name used when calling a remote service. */
char sif_call_sema_name[16] = {
#include "data_inc/D_00205830.inc"
};

/* Name used when creating the file slot semaphore. */
char fs_slot_sema_name[16] = {
#include "data_inc/D_00205840.inc"
};

/* Name used when creating the file request queue semaphore. */
char fs_queue_sema_name[16] = {
#include "data_inc/D_00205850.inc"
};

/* Jump table of a switch. */
u32 D_00205860[26] = {
#include "data_inc/D_00205860.inc"
};

/* Name used when creating the file service lock. */
char fs_lock_sema_name[16] = {
#include "data_inc/D_002058C8.inc"
};

char fs_alternate_signature_text[8] = {
#include "data_inc/D_002058D8.inc"
};

/* Semaphore name for the open request. */
char fs_open_sema_name[24] = {
#include "data_inc/D_002058E0.inc"
};

/* Semaphore name for the close request. */
char fs_close_sema_name[24] = {
#include "data_inc/D_002058F8.inc"
};

/* Semaphore name for the seek request. */
char fs_seek_sema_name[24] = {
#include "data_inc/D_00205910.inc"
};

/* Semaphore name for the read request. */
char fs_read_sema_name[24] = {
#include "data_inc/D_00205928.inc"
};

/* Semaphore name for the write request. */
char fs_write_sema_name[24] = {
#include "data_inc/D_00205940.inc"
};

/* Semaphore name for the control request. */
char fs_ioctl_sema_name[24] = {
#include "data_inc/D_00205958.inc"
};

/* Semaphore name for the extended control request. */
char fs_extended_ioctl_sema_name[24] = {
#include "data_inc/D_00205970.inc"
};

/* Semaphore name for a request that holds only a path. */
char fs_path_command_sema_name[24] = {
#include "data_inc/D_00205988.inc"
};

/* Semaphore name for the directory creation request. */
char fs_mkdir_sema_name[24] = {
#include "data_inc/D_002059A0.inc"
};

/* Semaphore name for the format request. */
char fs_format_sema_name[24] = {
#include "data_inc/D_002059B8.inc"
};

/* Semaphore name for the request with one word. */
char fs_add_driver_sema_name[24] = {
#include "data_inc/D_002059D0.inc"
};

/* Semaphore name for the directory close request. */
char fs_close_directory_sema_name[24] = {
#include "data_inc/D_002059E8.inc"
};

/* Semaphore name for the directory read request. */
char fs_read_directory_sema_name[24] = {
#include "data_inc/D_00205A00.inc"
};

/* Semaphore name for the status query request. */
char fs_get_status_sema_name[24] = {
#include "data_inc/D_00205A18.inc"
};

/* Semaphore name for the status change request. */
char fs_change_status_sema_name[24] = {
#include "data_inc/D_00205A30.inc"
};

/* Semaphore name for the rename request. */
char fs_rename_sema_name[24] = {
#include "data_inc/D_00205A48.inc"
};

/* Semaphore name for the sync request. */
char fs_sync_sema_name[24] = {
#include "data_inc/D_00205A60.inc"
};

/* Semaphore name for the mount request. */
char fs_mount_sema_name[24] = {
#include "data_inc/D_00205A78.inc"
};

/* Semaphore name for the wide seek request. */
char fs_seek_wide_sema_name[24] = {
#include "data_inc/D_00205A90.inc"
};

/* Semaphore name for the device control request. */
char fs_device_control_sema_name[24] = {
#include "data_inc/D_00205AA8.inc"
};

/* Semaphore name for the symbolic link request. */
char fs_symlink_sema_name[24] = {
#include "data_inc/D_00205AC0.inc"
};

/* Semaphore name for the request that reads a symbolic link. */
char fs_readlink_sema_name[24] = {
#include "data_inc/D_00205AD8.inc"
};

char module_alternate_signature_text[8] = {
#include "data_inc/D_00205AF0.inc"
};

/* Section name passed when the whole program file is to be loaded. */
char module_every_section_name[8] = {
#include "data_inc/D_00205AF8.inc"
};

/* Prefix used to construct the reboot argument. */
char sif_reboot_prefix[16] = {
#include "data_inc/D_00205B00.inc"
};

/* Reports the image supplied for reboot. */
char sif_reboot_format[32] = {
#include "data_inc/D_00205B10.inc"
};

/* Name supplied when creating the allocator semaphore. */
char malloc_sema_name[16] = {
#include "data_inc/D_00205B30.inc"
};

/* Name supplied when creating the exception semaphore. */
char exception_sema_name[16] = {
#include "data_inc/D_00205B40.inc"
};

/* Program name copied to the staging area when there is none. */
char exec_empty_program_name[8] = {0}; /* D_00205B50 */

char tlb_ranges_format[56] = {
#include "data_inc/D_00205B58.inc"
};

char tlb_kernel_overflow_message[24] = {
#include "data_inc/D_00205B90.inc"
};

char tlb_default_overflow_message[24] = {
#include "data_inc/D_00205BA8.inc"
};

char tlb_extended_overflow_message[24] = {
#include "data_inc/D_00205BC0.inc"
};

/* Number of bits needed for each byte value. */
u8 divdi_bit_lengths[256] = {
#include "data_inc/D_00205BD8.inc"
};

/* Number of bits needed for each byte value. */
u8 moddi_bit_lengths[256] = {
#include "data_inc/D_00205CD8.inc"
};

/* Number of bits needed for each byte value. */
u8 udivdi_bit_lengths[256] = {
#include "data_inc/D_00205DD8.inc"
};

/* Number of bits needed for each byte value. */
u8 umoddi_bit_lengths[256] = {
#include "data_inc/D_00205ED8.inc"
};

/* Landing addresses and ranges of the exception handlers of the main program. */
u32 boot_exception_table[37] = {
#include "data_inc/D_00206000.inc"
};

/* Module registration fills vacant entries or extends the checked record count. */
LoadedModuleRegistry SN_LOADED_RELMODS[1] = {
#include "data_inc/SN_LOADED_RELMODS.inc"
};

/* Exception frame records of one object file. */
u32 _GLOBAL_$F$_$_9type_info[225] = {
#include "data_inc/_GLOBAL_$F$_$_9type_info.inc"
};

/* Exception frame records of one object file. */
u32 _GLOBAL_$F$before__C9type_infoRC9type_info[286] = {
#include "data_inc/_GLOBAL_$F$before__C9type_infoRC9type_info.inc"
};

/* Exception frame records of one object file. */
u32 _GLOBAL_$F$terminate__Fv[229] = {
#include "data_inc/_GLOBAL_$F$terminate__Fv.inc"
};

/* Large positive powers used for decimal exponent scaling. */
u64 __mprec_bigtens[5] = {
#include "data_inc/__mprec_bigtens.inc"
};

/* Decimal powers used to scale the parsed mantissa. */
u64 __mprec_tens[25] = {
#include "data_inc/__mprec_tens.inc"
};

/* Small powers used for negative decimal exponents. */
u64 __mprec_tinytens[5] = {
#include "data_inc/__mprec_tinytens.inc"
};

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiSc[1] = {0}; /* __tiSc */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUc[1] = {0}; /* __tiUc */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUi[1] = {0}; /* __tiUi */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUl[1] = {0}; /* __tiUl */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUs[1] = {0}; /* __tiUs */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiUx[1] = {0}; /* __tiUx */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tib[1] = {0}; /* __tib */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tic[1] = {0}; /* __tic */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tid[1] = {0}; /* __tid */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tif[1] = {0}; /* __tif */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tii[1] = {0}; /* __tii */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __til[1] = {0}; /* __til */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tir[1] = {0}; /* __tir */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tis[1] = {0}; /* __tis */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiv[1] = {0}; /* __tiv */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tiw[1] = {0}; /* __tiw */

/* The builtin type accessor initializes the name and virtual table on first use. */
BuiltinTypeInfo __tix[1] = {0}; /* __tix */

/* Double precision infinity used during string conversion. */
u64 sn___infinity[1] = {
#include "data_inc/sn___infinity.inc"
};

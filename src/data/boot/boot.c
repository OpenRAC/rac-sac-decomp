/* Advanced before each call through the global destructor list. */
DataAddress boot_global_destructor_cursor[1] = {
#include "data_inc/D_001B1AC0.inc"
};

/* Mark of the library that reads the console settings. */
char boot_scf_library_version[16] = {
#include "data_inc/D_001CD9F0.inc"
};

/* Console settings that replace the real ones on a development unit. */
ConsoleSettings boot_scf_stored_settings[1] = {
#include "data_inc/D_001CDA00.inc"
};

/* Version text of the console, read once. */
u8 boot_scf_identifier[56] = {0}; /* D_001CDA08 */

/* Command number for the media mode request. */
s32 boot_cd_mmode_command[1] = {
#include "data_inc/D_001CF5E8.inc"
};

/* Size in bytes sent with the media mode command. */
s32 boot_cd_mmode_send_size[1] = {
#include "data_inc/D_001CF5EC.inc"
};

char boot_class_type_info_name[24] = {
#include "data_inc/D_001FBA28.inc"
};

char boot_si_type_info_name[24] = {
#include "data_inc/D_001FBA40.inc"
};

char boot_user_type_info_name[24] = {
#include "data_inc/D_001FBA58.inc"
};

char boot_bad_typeid_name[16] = {
#include "data_inc/D_001FBA70.inc"
};

char boot_bad_cast_name[16] = {
#include "data_inc/D_001FBA80.inc"
};

char boot_type_info_name[16] = {
#include "data_inc/D_001FBA90.inc"
};

char boot_bad_exception_name[16] = {
#include "data_inc/D_001FBAD0.inc"
};

char boot_exception_name[16] = {
#include "data_inc/D_001FBAE0.inc"
};

char boot_array_type_info_name[24] = {
#include "data_inc/D_001FBCC8.inc"
};

char boot_ptmd_type_info_name[24] = {
#include "data_inc/D_001FBCE0.inc"
};

char boot_ptmf_type_info_name[24] = {
#include "data_inc/D_001FBCF8.inc"
};

char boot_func_type_info_name[24] = {
#include "data_inc/D_001FBD10.inc"
};

char boot_builtin_type_info_name[24] = {
#include "data_inc/D_001FBD28.inc"
};

char boot_attr_type_info_name[24] = {
#include "data_inc/D_001FBD40.inc"
};

/* Type name passed to the runtime descriptor for pointer type info. */
char boot_pointer_type_info_name[24] = {
#include "data_inc/D_001FBD58.inc"
};

/* Infinity returned above the overflow limit. */
u32 boot_expf_overflow_result[1] = {
#include "data_inc/D_00203CA8.inc"
};

/* Two scale factors, then the factors for an overflow and an underflow. */
u64 boot_scalbn_constants[4] = {
#include "data_inc/D_00204378.inc"
};

/* File opened to read the system identifier. */
char boot_scf_identifier_path[16] = {
#include "data_inc/D_002044F8.inc"
};

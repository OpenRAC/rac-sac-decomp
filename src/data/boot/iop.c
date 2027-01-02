/* Checked before allocating memory from the remote heap. */
s32 iop_heap_bind_state[1] = {
#include "data_inc/D_001D01BC.inc"
};

char iop_reboot_image_path[24] = {
#include "data_inc/D_001FAC30.inc"
};

char iop_serial_module_path[24] = {
#include "data_inc/D_001FAC48.inc"
};

char iop_pad_module_path[24] = {
#include "data_inc/D_001FAC60.inc"
};

char iop_memory_card_module_path[24] = {
#include "data_inc/D_001FAC78.inc"
};

char iop_memory_card_server_module_path[24] = {
#include "data_inc/D_001FAC90.inc"
};

char iop_sound_device_module_path[24] = {
#include "data_inc/D_001FACA8.inc"
};

char iop_sound_library_module_path[24] = {
#include "data_inc/D_001FACC0.inc"
};

char iop_module_failed_format[24] = {
#include "data_inc/D_001FAE80.inc"
};

char iop_module_bind_error_message[40] = {
#include "data_inc/D_001FAE98.inc"
};

char iop_module_call_error_message[24] = {
#include "data_inc/D_001FAEC0.inc"
};

char iop_module_version_error_message[40] = {
#include "data_inc/D_001FAED8.inc"
};

char iop_module_error_code_format[24] = {
#include "data_inc/D_001FAF00.inc"
};

/* Module sent to the input output processor when the movie player starts. */
u8 IOPSideData[7232] = {
#include "data_inc/IOPSideData.inc"
};

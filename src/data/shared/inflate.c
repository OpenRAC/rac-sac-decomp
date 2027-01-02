InflateCode inflate_fixed_length_codes[512] = {
#include "data_inc/D_L01_002D3580.inc"
};

InflateCode inflate_fixed_distance_codes[32] = {
#include "data_inc/D_L01_002D3D80.inc"
};

/* Order in which the lengths of the length codes are stored. */
u16 inflate_code_length_order[20] = {
#include "data_inc/D_L01_002D3E00.inc"
};

char inflate_incorrect_header_check_text[24] = {
#include "data_inc/D_L01_002D3E28.inc"
};

char inflate_unknown_compression_method_text[32] = {
#include "data_inc/D_L01_002D3E40.inc"
};

char inflate_invalid_window_size_text[24] = {
#include "data_inc/D_L01_002D3E60.inc"
};

char inflate_unknown_header_flags_set_text[32] = {
#include "data_inc/D_L01_002D3E78.inc"
};

char inflate_header_crc_mismatch_text[24] = {
#include "data_inc/D_L01_002D3E98.inc"
};

char inflate_invalid_block_type_text[24] = {
#include "data_inc/D_L01_002D3EB0.inc"
};

char inflate_invalid_stored_block_lengths_text[32] = {
#include "data_inc/D_L01_002D3EC8.inc"
};

char inflate_too_many_length_or_distance_symbols_text[40] = {
#include "data_inc/D_L01_002D3EE8.inc"
};

char inflate_invalid_code_lengths_set_text[32] = {
#include "data_inc/D_L01_002D3F10.inc"
};

char inflate_invalid_bit_length_repeat_text[32] = {
#include "data_inc/D_L01_002D3F30.inc"
};

char inflate_invalid_literals_set_text[32] = {
#include "data_inc/D_L01_002D3F50.inc"
};

char inflate_invalid_distances_set_text[24] = {
#include "data_inc/D_L01_002D3F70.inc"
};

char inflate_invalid_literal_code_text[32] = {
#include "data_inc/D_L01_002D3F88.inc"
};

char inflate_invalid_distance_code_text[24] = {
#include "data_inc/D_L01_002D3FA8.inc"
};

char inflate_invalid_distance_too_far_back_text[32] = {
#include "data_inc/D_L01_002D3FC0.inc"
};

char inflate_incorrect_data_check_text[24] = {
#include "data_inc/D_L01_002D3FE0.inc"
};

char inflate_incorrect_length_check_text[24] = {
#include "data_inc/D_L01_002D3FF8.inc"
};

/* Jump table of a switch. */
u32 switch_inflate[32] = {
#include "data_inc/D_L01_002D4010.inc"
};

u16 inflate_length_bases[32] = {
#include "data_inc/D_L01_002D40C0.inc"
};

u16 inflate_length_extra_bits[32] = {
#include "data_inc/D_L01_002D4100.inc"
};

u16 inflate_distance_bases[32] = {
#include "data_inc/D_L01_002D4140.inc"
};

u16 inflate_distance_extra_bits[32] = {
#include "data_inc/D_L01_002D4180.inc"
};

char inflate_fast_invalid_distance_too_far_back_text[32] = {
#include "data_inc/D_L01_002D4288.inc"
};

char inflate_fast_invalid_distance_code_text[24] = {
#include "data_inc/D_L01_002D42A8.inc"
};

char inflate_fast_invalid_literal_code_text[32] = {
#include "data_inc/D_L01_002D42C0.inc"
};

char inflate_copyright[48] = {
#include "data_inc/inflate_copyright.inc"
};

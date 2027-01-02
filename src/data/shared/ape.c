/* Pools for small blocks, one for each size. */
MemoryBucket memory_buckets[9] = {
#include "data_inc/D_L01_0027FB98.inc"
};

/* Bytes lost because blocks are larger than asked for. */
s32 memory_bucket_waste[2] = {0}; /* D_L01_0027FE68 */

/* Buffer that holds the text made last. */
s32 string_buffer_index[1] = {0}; /* D_L01_002802B8 */

/* Number of the installed handler, negative without one. */
s32 dma_completion_handler[1] = {
#include "data_inc/D_L01_00280304.inc"
};

/* Number of the installed handler, negative without one. */
s32 dma_interrupt_handler[1] = {
#include "data_inc/D_L01_00280308.inc"
};

/* Controller port of the next input device. */
u8 next_input_port[4] = {0}; /* D_L01_0028030C */

u8 memory_heaps_ready[4] = {0}; /* D_L01_0028031C */

Ps2FileErrorName ps2_file_error_names[35] = {
#include "data_inc/D_L01_00280320.inc"
};

/* Number of the engine frame that the world was last updated in. */
s32 world_update_id[1] = {0}; /* D_L01_00280470 */

/* Time of the frame that the world was last drawn in. */
s32 world_render_time[1] = {0}; /* D_L01_00280474 */

DataAddress default_point_definition[1] = {0}; /* D_L01_00280494 */

/* Material of a highlight that hides what is behind it. */
DataAddress highlight_solid_material[1] = {0}; /* D_L01_00280498 */

/* Material of the second kind of highlight, which leaves the depth as it is. */
DataAddress highlight_blended_material[1] = {0}; /* D_L01_0028049C */

/* Lets new lights enter the sets by themselves. */
u8 light_auto_register_enabled[4] = {
#include "data_inc/D_L01_002804A8.inc"
};

char animation_float_channel_list_name[88] = {
#include "data_inc/D_L01_0028FB40.inc"
};

char animation_intensity_channel_list_name[96] = {
#include "data_inc/D_L01_0028FB98.inc"
};

char animation_field_of_view_channel_list_name[88] = {
#include "data_inc/D_L01_0028FBF8.inc"
};

char animation_fade_channel_list_name[88] = {
#include "data_inc/D_L01_0028FC50.inc"
};

char animation_vector_channel_list_name[88] = {
#include "data_inc/D_L01_0028FCA8.inc"
};

char animation_scale_channel_list_name[88] = {
#include "data_inc/D_L01_0028FD00.inc"
};

char animation_matrix_channel_list_name[88] = {
#include "data_inc/D_L01_0028FD58.inc"
};

char animation_color_channel_list_name[88] = {
#include "data_inc/D_L01_0028FDB0.inc"
};

char animation_light_color_channel_list_name[96] = {
#include "data_inc/D_L01_0028FE08.inc"
};

char animation_quaternion_channel_list_name[96] = {
#include "data_inc/D_L01_0028FE68.inc"
};

char animation_stream_list_name[96] = {
#include "data_inc/D_L01_00291EF0.inc"
};

char animation_stream_tag_list_name[96] = {
#include "data_inc/D_L01_00291F50.inc"
};

/* Texts that the engine headers leave in every unit; no code names them. */
char ape_animation_header_texts[5392] = {
#include "data_inc/D_L01_002C2C78.inc"
};

char ape_anim_channel_float_free_list_name[88] = {
#include "data_inc/D_L01_002C43A0.inc"
};

char ape_anim_stream_instance_free_list_name[96] = {
#include "data_inc/D_L01_002C4728.inc"
};

char ape_anim_stream_instance_tag_free_list_name[96] = {
#include "data_inc/D_L01_002C4788.inc"
};

char ape_anim_tree_node_name[16] = {
#include "data_inc/D_L01_002C47F8.inc"
};

char ape_anim_play_anim_node_name[24] = {
#include "data_inc/D_L01_002C4808.inc"
};

char ape_anim_joint_modifier_node_name[32] = {
#include "data_inc/D_L01_002C4820.inc"
};

char animation_library_motion_map_name[96] = {
#include "data_inc/D_L01_002C4858.inc"
};

/* Text whose hash is the name of the first library. */
char default_animation_library_name[8] = {
#include "data_inc/D_L01_002C48B8.inc"
};

char ape_anim_compositor_free_list_name[104] = {
#include "data_inc/D_L01_002C48C0.inc"
};

char animation_file_mode[8] = {
#include "data_inc/D_L01_002C4928.inc"
};

char animation_library_hash_field[8] = {
#include "data_inc/D_L01_002C4930.inc"
};

char ape_anim_procedural_node_name[24] = {
#include "data_inc/D_L01_002C4938.inc"
};

char ape_anim_merge_operator_node_name[32] = {
#include "data_inc/D_L01_002C4950.inc"
};

char ape_anim_blend_in_out_node_name[24] = {
#include "data_inc/D_L01_002C4970.inc"
};

char ape_anim_add_operator_node_name[24] = {
#include "data_inc/D_L01_002C4988.inc"
};

char ape_anim_additive_in_out_node_name[32] = {
#include "data_inc/D_L01_002C49A0.inc"
};

char ape_anim_ik_node_name[16] = {
#include "data_inc/D_L01_002C4C78.inc"
};

char rotation_channel_name[8] = {
#include "data_inc/D_L01_002C4C88.inc"
};

/* Name of the allocation exception; no code names it. */
char ape_core_bad_alloc_text[24] = {
#include "data_inc/D_L01_002C4CF8.inc"
};

/* An empty text. */
char engine_empty_text[8] = {0}; /* D_L01_002C4D10 */

/* Texts that the engine headers leave in every unit; no code names them. */
char ape_core_header_texts[5560] = {
#include "data_inc/D_L01_002C4D18.inc"
};

char bin_map_dump_title[24] = {
#include "data_inc/D_L01_002C6438.inc"
};

char bin_map_dump_header[64] = {
#include "data_inc/D_L01_002C6450.inc"
};

char bin_map_dump_total_memory_format[8] = {
#include "data_inc/D_L01_002C6490.inc"
};

char bin_map_dump_unused_memory_format[8] = {
#include "data_inc/D_L01_002C6498.inc"
};

char bin_map_dump_name_format[8] = {
#include "data_inc/D_L01_002C64A0.inc"
};

char memory_bucket_name_format[8] = {
#include "data_inc/D_L01_002C64E8.inc"
};

char ape_mem_bucket_alloc_signature[48] = {
#include "data_inc/D_L01_002C64F0.inc"
};

/* Source path and function texts that no code names. */
char ape_string_buffer_source_texts[152] = {
#include "data_inc/D_L01_002C6520.inc"
};

char string_buffer_empty_file_format[80] = {
#include "data_inc/D_L01_002C65B8.inc"
};

char ape_string_buffer_add_string_signature[64] = {
#include "data_inc/D_L01_002C6608.inc"
};

char string_buffer_overflow_text[40] = {
#include "data_inc/D_L01_002C6648.inc"
};

char ape_string_buffer_allocate_string_signature[48] = {
#include "data_inc/D_L01_002C6670.inc"
};

char image_archive_name[16] = {
#include "data_inc/D_L01_002C6860.inc"
};

char parent_directory_text[8] = {
#include "data_inc/D_L01_002C6950.inc"
};

char zip_file_open_format[16] = {
#include "data_inc/D_L01_002C6958.inc"
};

char zip_file_write_format[32] = {
#include "data_inc/D_L01_002C6968.inc"
};

/* Start of a cache entry that stands for every file with its extension. */
char any_name_pattern[8] = {
#include "data_inc/D_L01_002C6988.inc"
};

char ape_input_device_free_list_name[72] = {
#include "data_inc/D_L01_002C6B38.inc"
};

char input_recording_file_name[24] = {
#include "data_inc/D_L01_002C6B80.inc"
};

char input_recording_write_mode[4] = {
#include "data_inc/D_L01_002C6B98.inc"
};

/* Largest float: a rumble of this duration does not fade. */
f32 rumble_endless_duration[1] = {
#include "data_inc/D_L01_002C6B9C.inc"
};

char encrypted_archive_extension[8] = {
#include "data_inc/D_L01_002C6BA0.inc"
};

char inflate_init_version[8] = {
#include "data_inc/D_L01_002C6BA8.inc"
};

char current_directory_text[8] = {
#include "data_inc/D_L01_002C6BB0.inc"
};

/* Largest float: the search of the nearest segment starts with this distance. */
f32 spline_segment_start_distance[1] = {
#include "data_inc/D_L01_002C6CD0.inc"
};

/* Largest float: the search of the nearest point starts with this distance. */
f32 spline_curve_start_distance[1] = {
#include "data_inc/D_L01_002C6CD4.inc"
};

/* Name of the allocation exception; no code names it. */
char ape_ps2_bad_alloc_text[16] = {
#include "data_inc/D_L01_002C6D70.inc"
};

/* Empty arguments for the module that is stopped. */
char irx_stop_arguments[8] = {0}; /* D_L01_002C6D80 */

/* Warning of a function without code: path, line and function. */
char ape_ps2_not_coded_format[32] = {
#include "data_inc/D_L01_002C6D88.inc"
};

/* Texts that the engine headers leave in every unit; no code names them. */
char ape_ps2_header_texts[5328] = {
#include "data_inc/D_L01_002C6DA8.inc"
};

char irx_load_failure_format[24] = {
#include "data_inc/D_L01_002C8278.inc"
};

char irx_bind_failure_text[40] = {
#include "data_inc/D_L01_002C8290.inc"
};

char irx_call_failure_text[24] = {
#include "data_inc/D_L01_002C82B8.inc"
};

char irx_version_mismatch_text[40] = {
#include "data_inc/D_L01_002C82D0.inc"
};

char irx_error_code_format[24] = {
#include "data_inc/D_L01_002C82F8.inc"
};

char ape_ps2_source_path[64] = {
#include "data_inc/D_L01_002C8310.inc"
};

char ape_ps2_detect_cd_mmode_signature[32] = {
#include "data_inc/D_L01_002C8350.inc"
};

char banner_blank_lines_text[8] = {
#include "data_inc/D_L01_002C83F8.inc"
};

char banner_rule_text[88] = {
#include "data_inc/D_L01_002C8400.inc"
};

char banner_versions_format[32] = {
#include "data_inc/D_L01_002C8458.inc"
};

char banner_total_memory_format[24] = {
#include "data_inc/D_L01_002C8478.inc"
};

char banner_code_memory_format[24] = {
#include "data_inc/D_L01_002C8490.inc"
};

char banner_data_memory_format[24] = {
#include "data_inc/D_L01_002C84A8.inc"
};

char ape_core_mgr_system_shutdown_signature[48] = {
#include "data_inc/D_L01_002C84C0.inc"
};

/* Source path and function texts that no code names. */
char ape_ps2_dma_source_texts[128] = {
#include "data_inc/D_L01_002C84F0.inc"
};

char ape_ps2_input_header_path[40] = {
#include "data_inc/D_L01_002C8600.inc"
};

char ape_input_device_is_rumbling_signature[64] = {
#include "data_inc/D_L01_002C8628.inc"
};

char ape_input_device_stop_rumble_signature[56] = {
#include "data_inc/D_L01_002C8668.inc"
};

char ape_input_device_pause_rumble_signature[40] = {
#include "data_inc/D_L01_002C86A0.inc"
};

/* Source path and function texts that no code names. */
char ape_ps2_shell_pad_source_texts[128] = {
#include "data_inc/D_L01_002C86C8.inc"
};

char memory_allocation_failure_format[48] = {
#include "data_inc/D_L01_002C8938.inc"
};

char ps2_file_error_name_eperm[8] = {
#include "data_inc/D_L01_002C8988.inc"
};

char ps2_file_error_name_enoent[8] = {
#include "data_inc/D_L01_002C8990.inc"
};

char ps2_file_error_name_esrch[8] = {
#include "data_inc/D_L01_002C8998.inc"
};

char ps2_file_error_name_eintr[8] = {
#include "data_inc/D_L01_002C89A0.inc"
};

char ps2_file_error_name_eio[8] = {
#include "data_inc/D_L01_002C89A8.inc"
};

char ps2_file_error_name_enxio[8] = {
#include "data_inc/D_L01_002C89B0.inc"
};

char ps2_file_error_name_e2big[8] = {
#include "data_inc/D_L01_002C89B8.inc"
};

char ps2_file_error_name_enoexec[8] = {
#include "data_inc/D_L01_002C89C0.inc"
};

char ps2_file_error_name_ebadf[8] = {
#include "data_inc/D_L01_002C89C8.inc"
};

char ps2_file_error_name_echild[8] = {
#include "data_inc/D_L01_002C89D0.inc"
};

char ps2_file_error_name_eagain[8] = {
#include "data_inc/D_L01_002C89D8.inc"
};

char ps2_file_error_name_enomem[8] = {
#include "data_inc/D_L01_002C89E0.inc"
};

char ps2_file_error_name_eacces[8] = {
#include "data_inc/D_L01_002C89E8.inc"
};

char ps2_file_error_name_efault[8] = {
#include "data_inc/D_L01_002C89F0.inc"
};

char ps2_file_error_name_ebusy[8] = {
#include "data_inc/D_L01_002C89F8.inc"
};

char ps2_file_error_name_eexist[8] = {
#include "data_inc/D_L01_002C8A00.inc"
};

char ps2_file_error_name_exdev[8] = {
#include "data_inc/D_L01_002C8A08.inc"
};

char ps2_file_error_name_enodev[8] = {
#include "data_inc/D_L01_002C8A10.inc"
};

char ps2_file_error_name_enotdir[8] = {
#include "data_inc/D_L01_002C8A18.inc"
};

char ps2_file_error_name_eisdir[8] = {
#include "data_inc/D_L01_002C8A20.inc"
};

char ps2_file_error_name_enfile[8] = {
#include "data_inc/D_L01_002C8A28.inc"
};

char ps2_file_error_name_emfile[8] = {
#include "data_inc/D_L01_002C8A30.inc"
};

char ps2_file_error_name_enotty[8] = {
#include "data_inc/D_L01_002C8A38.inc"
};

char ps2_file_error_name_efbig[8] = {
#include "data_inc/D_L01_002C8A40.inc"
};

char ps2_file_error_name_enospc[8] = {
#include "data_inc/D_L01_002C8A48.inc"
};

char ps2_file_error_name_espipe[8] = {
#include "data_inc/D_L01_002C8A50.inc"
};

char ps2_file_error_name_erofs[8] = {
#include "data_inc/D_L01_002C8A58.inc"
};

char ps2_file_error_name_emlink[8] = {
#include "data_inc/D_L01_002C8A60.inc"
};

char ps2_file_error_name_epipe[8] = {
#include "data_inc/D_L01_002C8A68.inc"
};

char ps2_file_error_name_edom[8] = {
#include "data_inc/D_L01_002C8A70.inc"
};

char ps2_file_error_name_edeadlk[8] = {
#include "data_inc/D_L01_002C8A78.inc"
};

char ps2_file_error_name_enametoolong[16] = {
#include "data_inc/D_L01_002C8A80.inc"
};

char ps2_file_error_name_enolck[8] = {
#include "data_inc/D_L01_002C8A90.inc"
};

char ps2_file_error_name_enosys[8] = {
#include "data_inc/D_L01_002C8A98.inc"
};

char ps2_file_error_name_enotempty[16] = {
#include "data_inc/D_L01_002C8AA0.inc"
};

char unknown_file_error_format[16] = {
#include "data_inc/D_L01_002C8AB0.inc"
};

/* Name of the allocation exception; no code names it. */
char ape_world_bad_alloc_text[24] = {
#include "data_inc/D_L01_002C8E18.inc"
};

/* An empty text: no name, or a flag that is off. */
char world_empty_text[8] = {0}; /* D_L01_002C8E30 */

/* Texts that the engine headers leave in every unit; no code names them. */
char ape_world_header_texts[5664] = {
#include "data_inc/D_L01_002C8E38.inc"
};

char ape_world_source_path[56] = {
#include "data_inc/D_L01_002CA478.inc"
};

char ape_world_on_release_resource_cb_signature[56] = {
#include "data_inc/D_L01_002CA4B0.inc"
};

char release_callback_remark[48] = {
#include "data_inc/D_L01_002CA4E8.inc"
};

char ape_light_instance_free_list_name[96] = {
#include "data_inc/D_L01_002CA518.inc"
};

char ape_geom_instance_free_list_name[96] = {
#include "data_inc/D_L01_002CA578.inc"
};

char ape_emitter_instance_free_list_name[96] = {
#include "data_inc/D_L01_002CA5D8.inc"
};

char world_file_mode[8] = {
#include "data_inc/D_L01_002CA638.inc"
};

char ape_geom_def_free_list_name[80] = {
#include "data_inc/D_L01_002CA678.inc"
};

char ape_emitter_def_free_list_name[88] = {
#include "data_inc/D_L01_002CA770.inc"
};

char ape_collision_def_free_list_name[96] = {
#include "data_inc/D_L01_002CA830.inc"
};

char ape_point_def_free_list_name[96] = {
#include "data_inc/D_L01_002CA890.inc"
};

/* Jump table of a switch. */
u32 switch_ape_i_def_base_find[18] = {
#include "data_inc/D_L01_002CA8F0.inc"
};

char definition_dump_name_format[16] = {
#include "data_inc/D_L01_002CA938.inc"
};

char definition_dump_references_format[24] = {
#include "data_inc/D_L01_002CA948.inc"
};

char pvs_num_regions_field[16] = {
#include "data_inc/D_L01_002CA960.inc"
};

char pvs_region_id_field[16] = {
#include "data_inc/D_L01_002CA978.inc"
};

char pvs_vis_regions_mask_field[16] = {
#include "data_inc/D_L01_002CA988.inc"
};

char pvs_min_point_field[16] = {
#include "data_inc/D_L01_002CA998.inc"
};

char pvs_max_point_field[16] = {
#include "data_inc/D_L01_002CA9A8.inc"
};

char pvs_rotation_field[16] = {
#include "data_inc/D_L01_002CA9B8.inc"
};

char bone_parent_name_hash_field[16] = {
#include "data_inc/D_L01_002CA9E0.inc"
};

char skeleton_num_bones_field[16] = {
#include "data_inc/D_L01_002CAA10.inc"
};

char ape_skeleton_def_free_list_name[96] = {
#include "data_inc/D_L01_002CAA20.inc"
};

char world_bbox_min_field[8] = {
#include "data_inc/D_L01_002CAA80.inc"
};

char world_bbox_max_field[8] = {
#include "data_inc/D_L01_002CAA88.inc"
};

char geom_def_dump_title[16] = {
#include "data_inc/D_L01_002CAB28.inc"
};

char geom_def_dump_lod_count_format[16] = {
#include "data_inc/D_L01_002CAB38.inc"
};

char emitter_def_dump_title[16] = {
#include "data_inc/D_L01_002CAFE8.inc"
};

char collision_def_dump_title[16] = {
#include "data_inc/D_L01_002CB098.inc"
};

char world_log_location_format[16] = {
#include "data_inc/D_L01_002CB120.inc"
};

char instance_definition_missing_format[40] = {
#include "data_inc/D_L01_002CB198.inc"
};

char geom_instance_dump_title[16] = {
#include "data_inc/D_L01_002CB368.inc"
};

char light_instance_dump_title[16] = {
#include "data_inc/D_L01_002CB490.inc"
};

char ape_light_set_free_list_name[88] = {
#include "data_inc/D_L01_002CB4A0.inc"
};

char emitter_instance_dump_title[16] = {
#include "data_inc/D_L01_002CB4F8.inc"
};

char ape_collision_instance_source_path[88] = {
#include "data_inc/D_L01_002CB508.inc"
};

char ape_collision_instance_serialize_signature[72] = {
#include "data_inc/D_L01_002CB560.inc"
};

char ape_collision_instance_free_list_name[104] = {
#include "data_inc/D_L01_002CB5A8.inc"
};

char collision_instance_dump_title[24] = {
#include "data_inc/D_L01_002CB610.inc"
};

char camera_instance_dump_title[24] = {
#include "data_inc/D_L01_002CB628.inc"
};

char ape_point_instance_free_list_name[96] = {
#include "data_inc/D_L01_002CB640.inc"
};

char point_instance_dump_title[16] = {
#include "data_inc/D_L01_002CB6A0.inc"
};

char ape_skeleton_free_list_name[96] = {
#include "data_inc/D_L01_002CB6D8.inc"
};

DataAddress _10ApePhysics$m_physicsSystem[1] = {0}; /* _10ApePhysics$m_physicsSystem */

DataAddress _12ApeAllocator$s_pDefaultAllocator[1] = {0}; /* _12ApeAllocator$s_pDefaultAllocator */

u32 _12ApeAnimation$s_blendDepth[1] = {
#include "data_inc/_12ApeAnimation$s_blendDepth.inc"
};

/* Last identifier given to a handle; starts again after the largest short. */
u32 _13ApeDataHandle$AUTO_ID_COUNTER[1] = {0}; /* _13ApeDataHandle$AUTO_ID_COUNTER */

DataAddress _15ApeAnimTreeNode$s_profileBar[1] = {0}; /* _15ApeAnimTreeNode$s_profileBar */

u32 _15ApeStringBuffer$s_totalStrBufferSize[1] = {0}; /* _15ApeStringBuffer$s_totalStrBufferSize */

DataAddress _17ApeAnimChannelFov$s_pAllocator[1] = {0}; /* _17ApeAnimChannelFov$s_pAllocator */

DataAddress _18ApeAnimChannelFade$s_pAllocator[1] = {0}; /* _18ApeAnimChannelFade$s_pAllocator */

DataAddress _18ApeBucketAllocator$s_pDefaultAllocator[1] = {0}; /* _18ApeBucketAllocator$s_pDefaultAllocator */

DataAddress _19ApeAnimChannelColor$s_pAllocator[1] = {0}; /* _19ApeAnimChannelColor$s_pAllocator */

DataAddress _19ApeAnimChannelFloat$s_pAllocator[1] = {0}; /* _19ApeAnimChannelFloat$s_pAllocator */

DataAddress _19ApeAnimChannelScale$s_pAllocator[1] = {0}; /* _19ApeAnimChannelScale$s_pAllocator */

DataAddress _20ApeAnimChannelMatrix$s_pAllocator[1] = {0}; /* _20ApeAnimChannelMatrix$s_pAllocator */

DataAddress _20ApeAnimChannelVector$s_pAllocator[1] = {0}; /* _20ApeAnimChannelVector$s_pAllocator */

DataAddress _23ApeAnimChannelIntensity$s_pAllocator[1] = {0}; /* _23ApeAnimChannelIntensity$s_pAllocator */

DataAddress _24ApeAnimChannelLightColor$s_pAllocator[1] = {0}; /* _24ApeAnimChannelLightColor$s_pAllocator */

DataAddress _24ApeAnimChannelQuaternion$s_pAllocator[1] = {0}; /* _24ApeAnimChannelQuaternion$s_pAllocator */

u32 _30ApeStringBufferSerializeStruct$s_HEADER_ID[1] = {
#include "data_inc/_30ApeStringBufferSerializeStruct$s_HEADER_ID.inc"
};

u32 _8ApeCRC32$s_apeCrc32Table[256] = {
#include "data_inc/_8ApeCRC32$s_apeCrc32Table.inc"
};

u16 _9ApeSpline$s_debugLevel[3] = {0}; /* _9ApeSpline$s_debugLevel */

u8 _9ApeSpline$s_nSubDiv[1] = {
#include "data_inc/_9ApeSpline$s_nSubDiv.inc"
};

DataAddress _t12ApeTWorldMgr1Z11ApePointDef$s_pInst[1] = {0}; /* _t12ApeTWorldMgr1Z11ApePointDef$s_pInst */

DataAddress _t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst[1] = {0}; /* _t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst */

DataAddress _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst[1] = {0}; /* _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst */

DataAddress _t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst[1] = {0}; /* _t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst */

DataAddress _t12ApeTWorldMgr1Z16ApePointInstance$s_pInst[1] = {0}; /* _t12ApeTWorldMgr1Z16ApePointInstance$s_pInst */

DataAddress _t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst[1] = {0}; /* _t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst */

DataAddress _t12ApeTWorldMgr1Z20ApeCollisionInstance$s_pInst[1] = {0}; /* _t12ApeTWorldMgr1Z20ApeCollisionInstance$s_pInst */

VirtualEntry _vt$10ApeBaseObj[5] = {
#include "data_inc/_vt$10ApeBaseObj.inc"
};

VirtualEntry _vt$10ApeGeomDef[8] = {
#include "data_inc/_vt$10ApeGeomDef.inc"
};

VirtualEntry _vt$10ApeRamFile[8] = {
#include "data_inc/_vt$10ApeRamFile.inc"
};

VirtualEntry _vt$10ApeZipFile[8] = {
#include "data_inc/_vt$10ApeZipFile.inc"
};

VirtualEntry _vt$11ApeFreeList[6] = {
#include "data_inc/_vt$11ApeFreeList.inc"
};

VirtualEntry _vt$11ApeIDefBase[8] = {
#include "data_inc/_vt$11ApeIDefBase.inc"
};

VirtualEntry _vt$11ApePointDef[8] = {
#include "data_inc/_vt$11ApePointDef.inc"
};

VirtualEntry _vt$12ApeAllocator[6] = {
#include "data_inc/_vt$12ApeAllocator.inc"
};

VirtualEntry _vt$13ApeAnimIKNode[18] = {
#include "data_inc/_vt$13ApeAnimIKNode.inc"
};

VirtualEntry _vt$13ApeEmitterDef[8] = {
#include "data_inc/_vt$13ApeEmitterDef.inc"
};

VirtualEntry _vt$14ApeAnimChannel[21] = {
#include "data_inc/_vt$14ApeAnimChannel.inc"
};

VirtualEntry _vt$14ApeInputDevice[12] = {
#include "data_inc/_vt$14ApeInputDevice.inc"
};

VirtualEntry _vt$15ApeAnimTreeNode[18] = {
#include "data_inc/_vt$15ApeAnimTreeNode.inc"
};

VirtualEntry _vt$15ApeCollisionDef[8] = {
#include "data_inc/_vt$15ApeCollisionDef.inc"
};

VirtualEntry _vt$15ApeGeomInstance[13] = {
#include "data_inc/_vt$15ApeGeomInstance.inc"
};

VirtualEntry _vt$16ApeLightInstance[13] = {
#include "data_inc/_vt$16ApeLightInstance.inc"
};

VirtualEntry _vt$16ApePointInstance[13] = {
#include "data_inc/_vt$16ApePointInstance.inc"
};

VirtualEntry _vt$17ApeAnimChannelFov[21] = {
#include "data_inc/_vt$17ApeAnimChannelFov.inc"
};

VirtualEntry _vt$17ApeCameraInstance[13] = {
#include "data_inc/_vt$17ApeCameraInstance.inc"
};

VirtualEntry _vt$17ApePointMassJoint[8] = {
#include "data_inc/_vt$17ApePointMassJoint.inc"
};

VirtualEntry _vt$17ApePointMassPoint[9] = {
#include "data_inc/_vt$17ApePointMassPoint.inc"
};

VirtualEntry _vt$18ApeAnimChannelFade[21] = {
#include "data_inc/_vt$18ApeAnimChannelFade.inc"
};

VirtualEntry _vt$18ApeBucketAllocator[6] = {
#include "data_inc/_vt$18ApeBucketAllocator.inc"
};

VirtualEntry _vt$18ApeEmitterInstance[13] = {
#include "data_inc/_vt$18ApeEmitterInstance.inc"
};

VirtualEntry _vt$18ApeInputDeviceBase[12] = {
#include "data_inc/_vt$18ApeInputDeviceBase.inc"
};

VirtualEntry _vt$19ApeAnimChannelColor[21] = {
#include "data_inc/_vt$19ApeAnimChannelColor.inc"
};

VirtualEntry _vt$19ApeAnimChannelFloat[21] = {
#include "data_inc/_vt$19ApeAnimChannelFloat.inc"
};

VirtualEntry _vt$19ApeAnimChannelScale[30] = {
#include "data_inc/_vt$19ApeAnimChannelScale.inc"
};

VirtualEntry _vt$19ApeAnimPlayAnimNode[18] = {
#include "data_inc/_vt$19ApeAnimPlayAnimNode.inc"
};

VirtualEntry _vt$20ApeAnimChannelMatrix[21] = {
#include "data_inc/_vt$20ApeAnimChannelMatrix.inc"
};

VirtualEntry _vt$20ApeAnimChannelVector[30] = {
#include "data_inc/_vt$20ApeAnimChannelVector.inc"
};

VirtualEntry _vt$20ApeCollisionInstance[6] = {
#include "data_inc/_vt$20ApeCollisionInstance.inc"
};

VirtualEntry _vt$21ApeAnimBlendInOutNode[18] = {
#include "data_inc/_vt$21ApeAnimBlendInOutNode.inc"
};

VirtualEntry _vt$21ApeAnimProceduralNode[18] = {
#include "data_inc/_vt$21ApeAnimProceduralNode.inc"
};

VirtualEntry _vt$21ApeAnimStreamInstance[5] = {
#include "data_inc/_vt$21ApeAnimStreamInstance.inc"
};

VirtualEntry _vt$21ApePointMassBoneJoint[8] = {
#include "data_inc/_vt$21ApePointMassBoneJoint.inc"
};

VirtualEntry _vt$21ApePointMassBonePoint[9] = {
#include "data_inc/_vt$21ApePointMassBonePoint.inc"
};

VirtualEntry _vt$22ApeAnimAddOperatorNode[18] = {
#include "data_inc/_vt$22ApeAnimAddOperatorNode.inc"
};

VirtualEntry _vt$22ApePointMassConstraint[5] = {
#include "data_inc/_vt$22ApePointMassConstraint.inc"
};

VirtualEntry _vt$23ApeAnimChannelIntensity[21] = {
#include "data_inc/_vt$23ApeAnimChannelIntensity.inc"
};

VirtualEntry _vt$24ApeAnimAdditiveInOutNode[18] = {
#include "data_inc/_vt$24ApeAnimAdditiveInOutNode.inc"
};

VirtualEntry _vt$24ApeAnimChannelLightColor[21] = {
#include "data_inc/_vt$24ApeAnimChannelLightColor.inc"
};

VirtualEntry _vt$24ApeAnimChannelQuaternion[28] = {
#include "data_inc/_vt$24ApeAnimChannelQuaternion.inc"
};

VirtualEntry _vt$24ApeAnimJointModifierNode[18] = {
#include "data_inc/_vt$24ApeAnimJointModifierNode.inc"
};

VirtualEntry _vt$24ApeAnimMergeOperatorNode[18] = {
#include "data_inc/_vt$24ApeAnimMergeOperatorNode.inc"
};

VirtualEntry _vt$24ApeAnimStreamInstanceTag[5] = {
#include "data_inc/_vt$24ApeAnimStreamInstanceTag.inc"
};

VirtualEntry _vt$27ApeAnimLocalAddOperatorNode[18] = {
#include "data_inc/_vt$27ApeAnimLocalAddOperatorNode.inc"
};

VirtualEntry _vt$27ApePointMassPointConstraint[5] = {
#include "data_inc/_vt$27ApePointMassPointConstraint.inc"
};

VirtualEntry _vt$28ApePointMassLengthConstraint[5] = {
#include "data_inc/_vt$28ApePointMassLengthConstraint.inc"
};

VirtualEntry _vt$33ApePointMassFreezePointConstraint[5] = {
#include "data_inc/_vt$33ApePointMassFreezePointConstraint.inc"
};

VirtualEntry _vt$6ApePVS[5] = {
#include "data_inc/_vt$6ApePVS.inc"
};

VirtualEntry _vt$9ApeSpline[3] = {
#include "data_inc/_vt$9ApeSpline.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z11ApePointDef[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z11ApePointDef.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z13ApeEmitterDef[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z13ApeEmitterDef.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z14ApeInputDevice[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z14ApeInputDevice.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z15ApeCollisionDef[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z15ApeCollisionDef.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z15ApeGeomInstance[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z15ApeGeomInstance.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z16ApeLightInstance[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z16ApeLightInstance.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z16ApePointInstance[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z16ApePointInstance.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z17ApeAnimChannelFov[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z17ApeAnimChannelFov.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z18ApeAnimChannelFade[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z18ApeAnimChannelFade.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z18ApeEmitterInstance[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z18ApeEmitterInstance.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z19ApeAnimChannelColor[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z19ApeAnimChannelColor.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z19ApeAnimChannelFloat[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z19ApeAnimChannelFloat.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z20ApeAnimChannelMatrix[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z20ApeAnimChannelMatrix.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z20ApeAnimChannelVector[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z20ApeAnimChannelVector.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z20ApeCollisionInstance[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z20ApeCollisionInstance.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z21ApeAnimStreamInstance[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z21ApeAnimStreamInstance.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z23ApeAnimChannelIntensity[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z23ApeAnimChannelIntensity.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z24ApeAnimChannelLightColor[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z24ApeAnimChannelLightColor.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z24ApeAnimChannelQuaternion[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z24ApeAnimChannelQuaternion.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z24ApeAnimStreamInstanceTag[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z24ApeAnimStreamInstanceTag.inc"
};

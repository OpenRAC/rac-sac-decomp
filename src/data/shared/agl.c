/* Frame in which the copy for the effects was last asked for. */
s32 effect_frame_copy_time[1] = {0}; /* D_L01_0027E8E0 */

/* Texture that holds the copy of the frame for the effects. */
DataAddress effect_frame_copy_texture[1] = {0}; /* D_L01_0027E8E4 */

DataAddress default_topology[1] = {0}; /* D_L01_0027EBB4 */

/* Closes a list of vertex elements. */
VertexElement vertex_element_list_end[1] = {
#include "data_inc/D_L01_0027EBB8.inc"
};

/* Hardware primitive of each kind of mesh. */
s32 mesh_primitive_types[6] = {
#include "data_inc/D_L01_0027EBC8.inc"
};

/* Second vertex layout of the built-in primitives. */
VertexElement primitive_second_vertex_elements[4] = {
#include "data_inc/D_L01_0027EBE0.inc"
};

/* First vertex layout of the built-in primitives. */
VertexElement primitive_vertex_elements[4] = {
#include "data_inc/D_L01_0027EC10.inc"
};

/* Smallest width of a texture for each group of pixel formats. */
u8 vram_format_min_widths[16] = {
#include "data_inc/D_L01_0027EC80.inc"
};

/* Smallest height of a texture for each group of pixel formats. */
u8 vram_format_min_heights[16] = {
#include "data_inc/D_L01_0027EC90.inc"
};

Vu1MicroProgram vu1_micro_programs[9] = {
#include "data_inc/D_L01_0027ECA0.inc"
};

/* Words that fill the row and column registers. */
s32 vif_row_column_reset[4] = {
#include "data_inc/D_L01_0027ED30.inc"
};

/* Packet that loads each program. */
DataAddress vu0_micro_programs[4] = {0}; /* D_L01_0027ED40 */

/* Color of a fill without a color of its own. */
u32 screen_fill_color[4] = {
#include "data_inc/D_L01_0027ED50.inc"
};

/* Color of a copied picture without a color of its own. */
u32 screen_sprite_color[4] = {
#include "data_inc/D_L01_0027ED60.inc"
};

/* Color of a shifted copy without a color of its own. */
u32 screen_jitter_color[4] = {
#include "data_inc/D_L01_0027ED70.inc"
};

/* Shift of each of the copies. */
TexelOffset screen_jitter_offsets[4] = {
#include "data_inc/D_L01_0027ED80.inc"
};

/* Tells which of the copies are blended. */
u8 screen_jitter_blend_flags[8] = {
#include "data_inc/D_L01_0027ED88.inc"
};

/* Hardware usage of each usage in a mesh file. */
VertexUsageRow vertex_usage_map[10] = {
#include "data_inc/D_L01_0027F850.inc"
};

/* Hardware formats of each element type in a mesh file. */
VertexFormatTable vertex_format_map[1] = {
#include "data_inc/D_L01_0027F8A0.inc"
};

/* Color of the blurred picture; the code writes the last word. */
u32 blur_apply_color[4] = {
#include "data_inc/D_L01_0027FAC0.inc"
};

/* Times that the bright parts go down and up the chain of pictures. */
u32 bloom_pass_count[4] = {
#include "data_inc/D_L01_0027FAD0.inc"
};

u32 depth_display_color[4] = {
#include "data_inc/D_L01_0027FAE0.inc"
};

/* Color of the quads that clear the shadow bits. */
s32 shadow_clear_color[4] = {0}; /* D_L01_0027FAF0 */

/* Color that the separate shadow buffer starts with. */
s32 shadow_buffer_clear_color[4] = {
#include "data_inc/D_L01_0027FB00.inc"
};

/* Constant of the program that draws shadow volumes. */
u32 shadow_volume_first_constant[4] = {
#include "data_inc/D_L01_0027FB10.inc"
};

/* Constant of the program that draws shadow volumes. */
u32 shadow_volume_second_constant[4] = {
#include "data_inc/D_L01_0027FB20.inc"
};

u32 depth_invert_color[4] = {
#include "data_inc/D_L01_0027FB40.inc"
};

char movie_open_file_error[48] = {
#include "data_inc/D_L01_0028DD40.inc"
};

char agl_shader_source_file[40] = {
#include "data_inc/D_L01_002BE648.inc"
};

char agl_shader_load_signature[88] = {
#include "data_inc/D_L01_002BE670.inc"
};

char agl_shader_add_render_state_signature[48] = {
#include "data_inc/D_L01_002BE6C8.inc"
};

/* Name of a material without one. */
char agl_material_no_name_text[8] = {
#include "data_inc/D_L01_002BE6F8.inc"
};

/* Source files and signatures of the render parameter classes. */
char agl_render_params_static_text[280] = {
#include "data_inc/D_L01_002BE700.inc"
};

char agl_light_params_source_file[48] = {
#include "data_inc/D_L01_002BE818.inc"
};

char agl_light_create_shader_data_signature[80] = {
#include "data_inc/D_L01_002BE848.inc"
};

/* Shader of primitives with a texture. */
char primitive_textured_shader_name[16] = {
#include "data_inc/D_L01_002BF350.inc"
};

char agl_dump_name_format[8] = {
#include "data_inc/D_L01_002BF5E8.inc"
};

char agl_topology_free_list_name[88] = {
#include "data_inc/D_L01_002BF7B0.inc"
};

char topology_unset_name[8] = {
#include "data_inc/D_L01_002BF808.inc"
};

char topology_dump_title[8] = {
#include "data_inc/D_L01_002BF810.inc"
};

char topology_dump_mesh_count_format[16] = {
#include "data_inc/D_L01_002BF818.inc"
};

char topology_dump_reference_count_format[16] = {
#include "data_inc/D_L01_002BF828.inc"
};

char topology_dump_sphere_format[32] = {
#include "data_inc/D_L01_002BF838.inc"
};

char topology_center_field[8] = {
#include "data_inc/D_L01_002BF858.inc"
};

char topology_radius_field[8] = {
#include "data_inc/D_L01_002BF860.inc"
};

char topology_hash_field[8] = {
#include "data_inc/D_L01_002BF868.inc"
};

char agl_vtx_decl_free_list_name[80] = {
#include "data_inc/D_L01_002BF870.inc"
};

char agl_light_free_list_name[80] = {
#include "data_inc/D_L01_002BF8C0.inc"
};

char agl_static_particle_ring_free_list_name[120] = {
#include "data_inc/D_L01_002BF910.inc"
};

char agl_simple_particle_ring_free_list_name[120] = {
#include "data_inc/D_L01_002BF988.inc"
};

char bloom_process_name[8] = {
#include "data_inc/D_L01_002BFA00.inc"
};

char blur_process_name[8] = {
#include "data_inc/D_L01_002BFA08.inc"
};

char desaturation_process_name[16] = {
#include "data_inc/D_L01_002BFA10.inc"
};

char depth_of_field_process_name[8] = {
#include "data_inc/D_L01_002BFA20.inc"
};

char radial_blur_process_name[16] = {
#include "data_inc/D_L01_002BFA28.inc"
};

char mask_process_name[8] = {
#include "data_inc/D_L01_002BFA38.inc"
};

char agl_prim_cmnd_buf_render_signature[32] = {
#include "data_inc/D_L01_002BFE00.inc"
};

char primitive_material_label_format[16] = {
#include "data_inc/D_L01_002BFE20.inc"
};

/* Jump table of a switch. */
u32 switch_agl_prim_cmnd_buf_render[12] = {
#include "data_inc/D_L01_002BFE30.inc"
};

char render_list_dump_title_format[16] = {
#include "data_inc/D_L01_002BFE60.inc"
};

char agl_render_z_pass_source_path[72] = {
#include "data_inc/D_L01_002BFE70.inc"
};

char agl_render_mgr_render_z_begin_signature[48] = {
#include "data_inc/D_L01_002BFEB8.inc"
};

char agl_render_mgr_render_z_signature[64] = {
#include "data_inc/D_L01_002BFEE8.inc"
};

char default_render_target_name[16] = {
#include "data_inc/D_L01_002BFF28.inc"
};

char primary_render_target_name[24] = {
#include "data_inc/D_L01_002BFF38.inc"
};

char surface_render_target_name[24] = {
#include "data_inc/D_L01_002BFF50.inc"
};

char agl_deferred_destruction_obj_free_list_name[112] = {
#include "data_inc/D_L01_002BFFA0.inc"
};

/* Source path and function texts that no code names. */
char agl_stencil_shadows_source_texts[200] = {
#include "data_inc/D_L01_002C0010.inc"
};

char too_many_shadow_casters_text[40] = {
#include "data_inc/D_L01_002C00D8.inc"
};

char screen_warp_process_name[16] = {
#include "data_inc/D_L01_002C0140.inc"
};

/* Name of the allocation exception; no code names it. */
char agl_bad_alloc_text[24] = {
#include "data_inc/D_L01_002C01D0.inc"
};

/* Texts that the engine headers leave in every unit; no code names them. */
char agl_shader_header_texts[600] = {
#include "data_inc/D_L01_002C1488.inc"
};

/* Warning of unfinished code: path, line, function and remark. */
char agl_todo_format[32] = {
#include "data_inc/D_L01_002C16F8.inc"
};

char agl_ps2_gl_source_path[72] = {
#include "data_inc/D_L01_002C1718.inc"
};

char agl_ps2_get_video_mode_signature[32] = {
#include "data_inc/D_L01_002C1760.inc"
};

char agl_ps2_get_video_mode_remark[32] = {
#include "data_inc/D_L01_002C1780.inc"
};

/* Jump table of a switch. */
u32 switch_agl_ps2_create_primary_render_target[60] = {
#include "data_inc/D_L01_002C17A0.inc"
};

/* Jump table of a switch. */
u32 switch_agl_ps2_create_primary_render_target_2[60] = {
#include "data_inc/D_L01_002C1890.inc"
};

/* Jump table of a switch. */
u32 switch_agl_ps2_create_primary_render_target_3[59] = {
#include "data_inc/D_L01_002C1980.inc"
};

u32 D_L01_002C1A6C[1] = {0}; /* D_L01_002C1A6C */

char agl_ps2_wait_draw_done_signature[32] = {
#include "data_inc/D_L01_002C1A70.inc"
};

char draw_done_failure_format[48] = {
#include "data_inc/D_L01_002C1A90.inc"
};

char agl_begin_render_signature[32] = {
#include "data_inc/D_L01_002C1AC0.inc"
};

char agl_render_signature[32] = {
#include "data_inc/D_L01_002C1AE0.inc"
};

char agl_end_render_signature[32] = {
#include "data_inc/D_L01_002C1B00.inc"
};

char D_L01_002C1B20[8] = {
#include "data_inc/D_L01_002C1B20.inc"
};

char agl_flush_signature[40] = {
#include "data_inc/D_L01_002C1B28.inc"
};

/* Jump table of a switch. */
u32 switch_agl_ps2_vram_get_pixel_alloc_size[59] = {
#include "data_inc/D_L01_002C1B50.inc"
};

char post_process_bloom_name[8] = {
#include "data_inc/D_L01_002C1E48.inc"
};

char post_process_blur_name[8] = {
#include "data_inc/D_L01_002C1E50.inc"
};

char tim2_invalid_file_id_format[72] = {
#include "data_inc/D_L01_002C1F80.inc"
};

char tim2_invalid_wide_alignment_format[112] = {
#include "data_inc/D_L01_002C1FC8.inc"
};

char tim2_invalid_alignment_format[56] = {
#include "data_inc/D_L01_002C2038.inc"
};

char tim2_invalid_version_format[88] = {
#include "data_inc/D_L01_002C2070.inc"
};

char tim2_invalid_picture_count_format[64] = {
#include "data_inc/D_L01_002C20C8.inc"
};

char agl_ps2_sub_mesh_source_path[80] = {
#include "data_inc/D_L01_002C2550.inc"
};

char agl_sub_mesh_destructor_signature[32] = {
#include "data_inc/D_L01_002C25A0.inc"
};

char agl_sub_mesh_draw_mesh_signature[56] = {
#include "data_inc/D_L01_002C25C0.inc"
};

char agl_ps2_sub_mesh_display_list_source_path[88] = {
#include "data_inc/D_L01_002C25F8.inc"
};

char agl_ps2_build_mesh_inf_read_float2_signature[96] = {
#include "data_inc/D_L01_002C2650.inc"
};

char agl_ps2_vtx_decl_source_path[80] = {
#include "data_inc/D_L01_002C2780.inc"
};

char agl_vtx_decl_serialize_signature[80] = {
#include "data_inc/D_L01_002C27D0.inc"
};

/* Jump table of a switch. */
u32 switch_agl_post_proc_mgr_init_surfaces[60] = {
#include "data_inc/D_L01_002C2820.inc"
};

/* Jump table of a switch. */
u32 switch_agl_post_proc_mgr_init_surfaces_2[60] = {
#include "data_inc/D_L01_002C2910.inc"
};

/* Jump table of a switch. */
u32 switch_agl_post_proc_mgr_init_surfaces_3[60] = {
#include "data_inc/D_L01_002C2A00.inc"
};

/* Jump table of a switch. */
u32 switch_agl_post_proc_mgr_init_surfaces_4[60] = {
#include "data_inc/D_L01_002C2AF0.inc"
};

/* Name of the allocation exception; no code names it. */
char agl_shaders_bad_alloc_text[24] = {
#include "data_inc/D_L01_002CB760.inc"
};

/* Texts that the engine headers leave in every unit; no code names them. */
char agl_shaders_header_texts[4736] = {
#include "data_inc/D_L01_002CB798.inc"
};

char agl_ps2_shader_header_path[40] = {
#include "data_inc/D_L01_002CCA18.inc"
};

char agl_shaders_load_signature[88] = {
#include "data_inc/D_L01_002CCA40.inc"
};

/* Header texts and names of material fields that no code names. */
char agl_shader_and_material_texts[936] = {
#include "data_inc/D_L01_002CCA98.inc"
};

/* Jump table of a switch. */
u32 switch_agl_render_state_base_set_blend_mode[8] = {
#include "data_inc/D_L01_002D5910.inc"
};

DataAddress _12AglRenderMgr$s_pRenderTarget[1] = {0}; /* _12AglRenderMgr$s_pRenderTarget */

s32 _12AglRenderMgr$s_prevRenderTimestamp[1] = {0}; /* _12AglRenderMgr$s_prevRenderTimestamp */

s32 _12AglRenderMgr$s_renderTimestamp[1] = {0}; /* _12AglRenderMgr$s_renderTimestamp */

u8 _18AglPostProcMgrBase$s_PostProcInitialized[4] = {0}; /* _18AglPostProcMgrBase$s_PostProcInitialized */

u32 _18AglPostProcMgrBase$s_ProcHandlerQueue[5] = {0}; /* _18AglPostProcMgrBase$s_ProcHandlerQueue */

u16 _18AglPostProcMgrBase$s_RTHeight[1] = {0}; /* _18AglPostProcMgrBase$s_RTHeight */

u16 _18AglPostProcMgrBase$s_RTWidth[1] = {0}; /* _18AglPostProcMgrBase$s_RTWidth */

u8 _18AglPostProcMgrBase$s_numOfFxHandlers[SIZE__18AglPostProcMgrBase$s_numOfFxHandlers] = {0}; /* _18AglPostProcMgrBase$s_numOfFxHandlers */

u8 _19AglStencilShadowMgr$s_initialized[16] = {0}; /* _19AglStencilShadowMgr$s_initialized */

u16 _21AglStencilShadowsBase$s_numOfRenderingShadowCasters[2] = {0}; /* _21AglStencilShadowsBase$s_numOfRenderingShadowCasters */

s32 _21AglStencilShadowsBase$s_shadowAlgorithm[1] = {
#include "data_inc/_21AglStencilShadowsBase$s_shadowAlgorithm.inc"
};

f32 _21AglStencilShadowsBase$s_shadowFarZCull[1] = {
#include "data_inc/_21AglStencilShadowsBase$s_shadowFarZCull.inc"
};

f32 _23AglStencilShadowMgrBase$s_LightCosAngleLimit[1] = {0}; /* _23AglStencilShadowMgrBase$s_LightCosAngleLimit */

u32 _23AglStencilShadowMgrBase$s_numOfShadowCasters[1] = {0}; /* _23AglStencilShadowMgrBase$s_numOfShadowCasters */

DataAddress _t15AglTDeferredMgr1Z11AglTopology$s_pInst[1] = {0}; /* _t15AglTDeferredMgr1Z11AglTopology$s_pInst */

VirtualEntry _vt$10AglSubMesh[5] = {
#include "data_inc/_vt$10AglSubMesh.inc"
};

VirtualEntry _vt$11AglMaterial[5] = {
#include "data_inc/_vt$11AglMaterial.inc"
};

VirtualEntry _vt$11AglPtlMover[3] = {
#include "data_inc/_vt$11AglPtlMover.inc"
};

VirtualEntry _vt$11AglTopology[5] = {
#include "data_inc/_vt$11AglTopology.inc"
};

VirtualEntry _vt$12AglIPostProc[4] = {
#include "data_inc/_vt$12AglIPostProc.inc"
};

VirtualEntry _vt$12AglMovieBase[3] = {
#include "data_inc/_vt$12AglMovieBase.inc"
};

VirtualEntry _vt$12AglPtlUVAnim[3] = {
#include "data_inc/_vt$12AglPtlUVAnim.inc"
};

VirtualEntry _vt$13AglLoadScreen[4] = {
#include "data_inc/_vt$13AglLoadScreen.inc"
};

VirtualEntry _vt$13AglPtlInitBox[4] = {
#include "data_inc/_vt$13AglPtlInitBox.inc"
};

VirtualEntry _vt$13AglPtlRotator[3] = {
#include "data_inc/_vt$13AglPtlRotator.inc"
};

VirtualEntry _vt$13AglShaderBase[3] = {
#include "data_inc/_vt$13AglShaderBase.inc"
};

VirtualEntry _vt$14AglIRenderList[8] = {
#include "data_inc/_vt$14AglIRenderList.inc"
};

VirtualEntry _vt$14AglPostProcDoF[4] = {
#include "data_inc/_vt$14AglPostProcDoF.inc"
};

VirtualEntry _vt$15AglPostProcBlur[4] = {
#include "data_inc/_vt$15AglPostProcBlur.inc"
};

VirtualEntry _vt$15AglPostProcMask[4] = {
#include "data_inc/_vt$15AglPostProcMask.inc"
};

VirtualEntry _vt$15AglRenderListUI[8] = {
#include "data_inc/_vt$15AglRenderListUI.inc"
};

VirtualEntry _vt$15AglRenderTarget[7] = {
#include "data_inc/_vt$15AglRenderTarget.inc"
};

VirtualEntry _vt$16AglIPtlContainer[8] = {
#include "data_inc/_vt$16AglIPtlContainer.inc"
};

VirtualEntry _vt$16AglPostProcBloom[4] = {
#include "data_inc/_vt$16AglPostProcBloom.inc"
};

VirtualEntry _vt$16AglPtlColorTable[3] = {
#include "data_inc/_vt$16AglPtlColorTable.inc"
};

VirtualEntry _vt$16AglPtlInitSphere[4] = {
#include "data_inc/_vt$16AglPtlInitSphere.inc"
};

VirtualEntry _vt$16AglPtlScaleTable[3] = {
#include "data_inc/_vt$16AglPtlScaleTable.inc"
};

VirtualEntry _vt$16AglShaderProfile[] = {
#include "data_inc/_vt$16AglShaderProfile.inc"
};

VirtualEntry _vt$17AglPtlConstrainer[3] = {
#include "data_inc/_vt$17AglPtlConstrainer.inc"
};

VirtualEntry _vt$17AglStencilShadows[13] = {
#include "data_inc/_vt$17AglStencilShadows.inc"
};

VirtualEntry _vt$18AglPostProcDoFBase[4] = {
#include "data_inc/_vt$18AglPostProcDoFBase.inc"
};

VirtualEntry _vt$19AglPostProcBlurBase[4] = {
#include "data_inc/_vt$19AglPostProcBlurBase.inc"
};

VirtualEntry _vt$19AglPostProcMaskBase[4] = {
#include "data_inc/_vt$19AglPostProcMaskBase.inc"
};

VirtualEntry _vt$19AglRenderListOpaque[8] = {
#include "data_inc/_vt$19AglRenderListOpaque.inc"
};

VirtualEntry _vt$19AglRenderTargetBase[7] = {
#include "data_inc/_vt$19AglRenderTargetBase.inc"
};

VirtualEntry _vt$20AglPostProcBloomBase[4] = {
#include "data_inc/_vt$20AglPostProcBloomBase.inc"
};

VirtualEntry _vt$20AglPostProcContainer[5] = {
#include "data_inc/_vt$20AglPostProcContainer.inc"
};

VirtualEntry _vt$20AglPtlInitBoxSurface[4] = {
#include "data_inc/_vt$20AglPtlInitBoxSurface.inc"
};

VirtualEntry _vt$21AglPostProcRadialBlur[4] = {
#include "data_inc/_vt$21AglPostProcRadialBlur.inc"
};

VirtualEntry _vt$21AglPostProcScreenWarp[4] = {
#include "data_inc/_vt$21AglPostProcScreenWarp.inc"
};

VirtualEntry _vt$21AglSimplePtlContainer[8] = {
#include "data_inc/_vt$21AglSimplePtlContainer.inc"
};

VirtualEntry _vt$21AglStaticPtlContainer[8] = {
#include "data_inc/_vt$21AglStaticPtlContainer.inc"
};

VirtualEntry _vt$21AglStencilShadowsBase[13] = {
#include "data_inc/_vt$21AglStencilShadowsBase.inc"
};

VirtualEntry _vt$23AglPostProcDesaturation[4] = {
#include "data_inc/_vt$23AglPostProcDesaturation.inc"
};

VirtualEntry _vt$23AglPtlInitSphereSurface[4] = {
#include "data_inc/_vt$23AglPtlInitSphereSurface.inc"
};

VirtualEntry _vt$24AglPostProcContainerBase[5] = {
#include "data_inc/_vt$24AglPostProcContainerBase.inc"
};

VirtualEntry _vt$24AglRenderListTranslucent[8] = {
#include "data_inc/_vt$24AglRenderListTranslucent.inc"
};

VirtualEntry _vt$25AglPostProcRadialBlurBase[4] = {
#include "data_inc/_vt$25AglPostProcRadialBlurBase.inc"
};

VirtualEntry _vt$25AglPostProcScreenWarpBase[4] = {
#include "data_inc/_vt$25AglPostProcScreenWarpBase.inc"
};

VirtualEntry _vt$27AglPostProcDesaturationBase[4] = {
#include "data_inc/_vt$27AglPostProcDesaturationBase.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z10AglVtxDecl[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z10AglVtxDecl.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z11AglTopology[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z11AglTopology.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z25AglDeferredDestructionObj[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z25AglDeferredDestructionObj.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z8AglLight[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z8AglLight.inc"
};

VirtualEntry _vt$t16AglTPtlContainer1Z12AglSimplePtl[8] = {
#include "data_inc/_vt$t16AglTPtlContainer1Z12AglSimplePtl.inc"
};

VirtualEntry _vt$t16AglTPtlContainer1Z12AglStaticPtl[8] = {
#include "data_inc/_vt$t16AglTPtlContainer1Z12AglStaticPtl.inc"
};

u8 aglTextureWhiteBmp_data[248] = {
#include "data_inc/aglTextureWhiteBmp_data.inc"
};

u32 aglTextureWhiteBmp_size[2] = {
#include "data_inc/aglTextureWhiteBmp_size.inc"
};

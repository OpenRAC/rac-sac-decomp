/* Buffer that the next printable asset name takes. */
s32 asset_debug_name_index[1] = {0}; /* D_L01_0027DFD4 */

/* Names of the asset groups, kept beside the loader data. */
TextAddress loader_asset_group_names[14] = {
#include "data_inc/D_L01_0027DFD8.inc"
};

char nurbs_path_format[8] = {
#include "data_inc/D_L01_002BB230.inc"
};

/* Mark at the start of the collision of a model. */
char collision_primitives_mark[8] = {
#include "data_inc/D_L01_002BB238.inc"
};

char geom_def_allocator_signature[80] = {
#include "data_inc/D_L01_002BB240.inc"
};

char geom_instance_allocator_signature[96] = {
#include "data_inc/D_L01_002BB290.inc"
};

/* Source file and signature for the asserts of the type setup. */
char loader_init_type_assert_text[72] = {
#include "data_inc/D_L01_002BB2F0.inc"
};

char mesh_handles_full_text[88] = {
#include "data_inc/D_L01_002BB338.inc"
};

char character_missing_format[40] = {
#include "data_inc/D_L01_002BB390.inc"
};

char model_missing_format[32] = {
#include "data_inc/D_L01_002BB3B8.inc"
};

char model_found_by_name_format[32] = {
#include "data_inc/D_L01_002BB3D8.inc"
};

char load_model_by_name_signature[56] = {
#include "data_inc/D_L01_002BB3F8.inc"
};

char model_found_by_signature_format[48] = {
#include "data_inc/D_L01_002BB430.inc"
};

char load_model_by_signature_signature[56] = {
#include "data_inc/D_L01_002BB460.inc"
};

char null_name_text[8] = {
#include "data_inc/D_L01_002BB498.inc"
};

char asset_id_format[8] = {
#include "data_inc/D_L01_002BB4A0.inc"
};

char ignore_data_tag_path[32] = {
#include "data_inc/D_L01_002BB4A8.inc"
};

char level_data_name_attribute[8] = {
#include "data_inc/D_L01_002BB4C8.inc"
};

char texture_set_tag_path[32] = {
#include "data_inc/D_L01_002BB4D0.inc"
};

char texture_set_material_attribute[16] = {
#include "data_inc/D_L01_002BB4F0.inc"
};

char texture_set_texture_tag[8] = {
#include "data_inc/D_L01_002BB500.inc"
};

char ignore_data_path_format[16] = {
#include "data_inc/D_L01_002BB508.inc"
};

char ignore_data_root_tag[8] = {
#include "data_inc/D_L01_002BB518.inc"
};

char ignore_data_shrubs_tag[8] = {
#include "data_inc/D_L01_002BB520.inc"
};

char ignore_data_shrub_list_tag[16] = {
#include "data_inc/D_L01_002BB528.inc"
};

char ignore_data_shrub_tag[8] = {
#include "data_inc/D_L01_002BB538.inc"
};

char ignore_data_ignore_attribute[8] = {
#include "data_inc/D_L01_002BB540.inc"
};

char ignore_data_ties_tag[8] = {
#include "data_inc/D_L01_002BB548.inc"
};

char ignore_data_tie_list_tag[8] = {
#include "data_inc/D_L01_002BB550.inc"
};

char ignore_data_tie_tag[8] = {
#include "data_inc/D_L01_002BB558.inc"
};

/* Jump table of a switch. */
u32 switch_loader_init_moby_table_data[32] = {
#include "data_inc/D_L01_002BB560.inc"
};

char loader_asset_group_name_default[8] = {
#include "data_inc/D_L01_002BD068.inc"
};

char loader_asset_group_name_gde[8] = {
#include "data_inc/D_L01_002BD070.inc"
};

char loader_asset_group_name_skies[8] = {
#include "data_inc/D_L01_002BD078.inc"
};

char loader_asset_group_name_coll[8] = {
#include "data_inc/D_L01_002BD080.inc"
};

char loader_asset_group_name_bog[8] = {
#include "data_inc/D_L01_002BD088.inc"
};

char loader_asset_group_name_snd[8] = {
#include "data_inc/D_L01_002BD090.inc"
};

char loader_asset_group_name_mobys[8] = {
#include "data_inc/D_L01_002BD098.inc"
};

char loader_asset_group_name_ties[8] = {
#include "data_inc/D_L01_002BD0A0.inc"
};

char loader_asset_group_name_shrubs[8] = {
#include "data_inc/D_L01_002BD0A8.inc"
};

char loader_asset_group_name_textures[16] = {
#include "data_inc/D_L01_002BD0B0.inc"
};

char loader_asset_group_name_particles[16] = {
#include "data_inc/D_L01_002BD0C0.inc"
};

char loader_asset_group_name_ui[8] = {
#include "data_inc/D_L01_002BD0D0.inc"
};

char loader_asset_group_name_global[8] = {
#include "data_inc/D_L01_002BD0D8.inc"
};

char loader_asset_group_name_nav[8] = {
#include "data_inc/D_L01_002BD0E0.inc"
};

VirtualEntry _vt$17LOADER_TextureSet[3] = {
#include "data_inc/_vt$17LOADER_TextureSet.inc"
};

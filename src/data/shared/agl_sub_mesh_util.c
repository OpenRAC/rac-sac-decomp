/* First vertex layout of the utility meshes. */
VertexElement sub_mesh_vertex_elements[4] = {
#include "data_inc/D_L01_0027EAD0.inc"
};

/* Second vertex layout of the utility meshes. */
VertexElement sub_mesh_second_vertex_elements[4] = {
#include "data_inc/D_L01_0027EB00.inc"
};

u8 sub_mesh_vertex_layouts_ready[8] = {0}; /* D_L01_0027EB30 */

/* Two corners for each edge of the cube. */
CubeEdge cube_edges[12] = {
#include "data_inc/D_L01_0027EB38.inc"
};

/* Ends of the three colored axes. */
ColoredVertex basis_vertices[6] = {
#include "data_inc/D_L01_0027EB50.inc"
};

char agl_sub_mesh_free_list_name[80] = {
#include "data_inc/D_L01_002BF658.inc"
};

char created_quad_name[8] = {
#include "data_inc/D_L01_002BF778.inc"
};

char created_mesh_name[8] = {
#include "data_inc/D_L01_002BF780.inc"
};

char created_sphere_name[8] = {
#include "data_inc/D_L01_002BF788.inc"
};

char created_indexed_sphere_name[16] = {
#include "data_inc/D_L01_002BF790.inc"
};

char created_cube_name[8] = {
#include "data_inc/D_L01_002BF7A0.inc"
};

char created_basis_name[8] = {
#include "data_inc/D_L01_002BF7A8.inc"
};

DataAddress _t15AglTDeferredMgr1Z10AglSubMesh$s_pInst[2] = {0}; /* _t15AglTDeferredMgr1Z10AglSubMesh$s_pInst */

VirtualEntry _vt$t12ApeTFreeList1Z10AglSubMesh[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z10AglSubMesh.inc"
};

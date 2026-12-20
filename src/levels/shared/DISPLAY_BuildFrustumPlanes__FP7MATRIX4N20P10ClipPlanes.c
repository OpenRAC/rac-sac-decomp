/* DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes -- 2508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the clip matrix from the (optional) world, view and projection
 * matrices, extracts three sets of frustum planes from it and normalises them.
 */

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct Plane {
    float x;
    float y;
    float z;
    float w;
} Plane;

typedef struct ClipPlanes {
    Plane guard[6];   /* 0x00 */
    Plane view[6];    /* 0x60 */
    Plane inner[4];   /* 0xC0 */
} ClipPlanes;

extern MATRIX4 g_display_ViewMtx;
extern MATRIX4 g_display_ProjMtx;
extern MATRIX4 g_display_ClipMtx;
extern ClipPlanes g_WorldClipPlanes;

extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern float sqrtf(float v);

void DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes(MATRIX4 *world, MATRIX4 *viewMtx, MATRIX4 *projMtx,
                                                            ClipPlanes *planes)
{
    MATRIX4 view;
    MATRIX4 proj;
    MATRIX4 worldCopy;
    MATRIX4 worldView;
    float gx = 8.333333f;
    float gy = 14.705882f;
    float ix = 4.2666669f;
    float iy = 7.5294118f;
    float *m;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    if (planes == 0)
        planes = &g_WorldClipPlanes;
    if (viewMtx == 0)
        viewMtx = &g_display_ViewMtx;
    if (projMtx == 0)
        projMtx = &g_display_ProjMtx;

    view = *viewMtx;
    proj = *projMtx;

    if (world != 0) {
        worldCopy = *world;
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&worldView, &worldCopy, &view);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&g_display_ClipMtx, &worldView, &proj);
    } else {
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&g_display_ClipMtx, &view, &proj);
    }

    m = g_display_ClipMtx.m;

    planes->view[0].x = m[3] + m[0];
    planes->view[0].y = m[7] + m[4];
    planes->view[0].z = m[11] + m[8];
    planes->view[0].w = m[15] + m[12];
    planes->guard[0].x = gx * m[3] + m[0];
    planes->guard[0].y = gx * m[7] + m[4];
    planes->guard[0].z = gx * m[11] + m[8];
    planes->guard[0].w = gx * m[15] + m[12];
    planes->inner[0].x = ix * m[3] + m[0];
    planes->inner[0].y = ix * m[7] + m[4];
    planes->inner[0].z = ix * m[11] + m[8];
    planes->inner[0].w = ix * m[15] + m[12];

    planes->view[1].x = m[3] - m[0];
    planes->view[1].y = m[7] - m[4];
    planes->view[1].z = m[11] - m[8];
    planes->view[1].w = m[15] - m[12];
    planes->guard[1].x = gx * m[3] - m[0];
    planes->guard[1].y = gx * m[7] - m[4];
    planes->guard[1].z = gx * m[11] - m[8];
    planes->guard[1].w = gx * m[15] - m[12];
    planes->inner[1].x = ix * m[3] - m[0];
    planes->inner[1].y = ix * m[7] - m[4];
    planes->inner[1].z = ix * m[11] - m[8];
    planes->inner[1].w = ix * m[15] - m[12];

    planes->view[2].x = m[3] + m[1];
    planes->view[2].y = m[7] + m[5];
    planes->view[2].z = m[11] + m[9];
    planes->view[2].w = m[15] + m[13];
    planes->guard[2].x = gy * m[3] + m[1];
    planes->guard[2].y = gy * m[7] + m[5];
    planes->guard[2].z = gy * m[11] + m[9];
    planes->guard[2].w = gy * m[15] + m[13];
    planes->inner[2].x = iy * m[3] + m[1];
    planes->inner[2].y = iy * m[7] + m[5];
    planes->inner[2].z = iy * m[11] + m[9];
    planes->inner[2].w = iy * m[15] + m[13];

    planes->view[3].x = m[3] - m[1];
    planes->view[3].y = m[7] - m[5];
    planes->view[3].z = m[11] - m[9];
    planes->view[3].w = m[15] - m[13];
    planes->guard[3].x = gy * m[3] - m[1];
    planes->guard[3].y = gy * m[7] - m[5];
    planes->guard[3].z = gy * m[11] - m[9];
    planes->guard[3].w = gy * m[15] - m[13];
    planes->inner[3].x = iy * m[3] - m[1];
    planes->inner[3].y = iy * m[7] - m[5];
    planes->inner[3].z = iy * m[11] - m[9];
    planes->inner[3].w = iy * m[15] - m[13];

    planes->view[4].x = m[3] + m[2];
    planes->view[4].y = m[7] + m[6];
    planes->view[4].z = m[11] + m[10];
    planes->view[4].w = m[15] + m[14];
    planes->guard[4].x = m[3] * 20.0f + m[2];
    planes->guard[4].y = m[7] * 20.0f + m[6];
    planes->guard[4].z = m[11] * 20.0f + m[10];
    planes->guard[4].w = m[15] * 20.0f + m[14];

    planes->view[5].x = m[3] - m[2];
    planes->view[5].y = m[7] - m[6];
    planes->view[5].z = m[11] - m[10];
    planes->view[5].w = m[15] - m[14];
    planes->guard[5].x = m[3] - m[2];
    planes->guard[5].y = m[7] - m[6];
    planes->guard[5].z = m[11] - m[10];
    planes->guard[5].w = m[15] - m[14];

    for (i = 0; i < 6; i++) {
        float len = sqrtf(planes->view[i].x * planes->view[i].x + planes->view[i].y * planes->view[i].y + planes->view[i].z * planes->view[i].z);
        if (len > 0.0001f) {
            float inv = 1.0f / len;
            planes->view[i].x *= inv;
            planes->view[i].y *= inv;
            planes->view[i].z *= inv;
            planes->view[i].w *= inv;
        }
    }
    for (j = 0; j < 6; j++) {
        float len = sqrtf(planes->guard[j].x * planes->guard[j].x + planes->guard[j].y * planes->guard[j].y + planes->guard[j].z * planes->guard[j].z);
        if (len > 0.0001f) {
            float inv = 1.0f / len;
            planes->guard[j].x *= inv;
            planes->guard[j].y *= inv;
            planes->guard[j].z *= inv;
            planes->guard[j].w *= inv;
        }
    }
    for (k = 0; k < 4; k++) {
        float len = sqrtf(planes->inner[k].x * planes->inner[k].x + planes->inner[k].y * planes->inner[k].y + planes->inner[k].z * planes->inner[k].z);
        if (len > 0.0001f) {
            float inv = 1.0f / len;
            planes->inner[k].x *= inv;
            planes->inner[k].y *= inv;
            planes->inner[k].z *= inv;
            planes->inner[k].w *= inv;
        }
    }
}

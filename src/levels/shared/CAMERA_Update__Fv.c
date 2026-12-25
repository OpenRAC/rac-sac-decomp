/* CAMERA_Update__Fv -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the active update function of both camera systems, each starting from the current field of
 * view, then copies the matrix and the field of view of the displayed system to the camera. A
 * system without an update function has no matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/CAMERA_Update__Fv.c.
 */

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef MATRIX4 *CameraUpdateFn(float *fovX, float *fovY, int system, void *context);

typedef struct CameraSystemEntry {
    CameraUpdateFn *update;                 /* 0x00 */
    void *context;                          /* 0x04 */
} CameraSystemEntry;

typedef struct CameraSystem {
    CameraSystemEntry entries[4];           /* 0x00 */
    int selected;                           /* 0x20 */
    MATRIX4 *result;                        /* 0x24 */
    float fovX;                             /* 0x28 */
    float fovY;                             /* 0x2C */
} CameraSystem;

extern CameraSystem D_FE_0013F650[2];
extern float D_FE_0013F638;
extern float D_FE_0013F63C;
extern int g_cam_displaySystemID;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_cam_updatedThisFrame;
extern unsigned char g_cam_HasBeenUpdated;
extern void CAMERA_SetFovX__Ff(float fov);
extern void CAMERA_StoreThisFrameLastUpdatedFov__Fv(void);

void CAMERA_Update__Fv(void)
{
    CameraSystem *active;
    int i;

    for (i = 0; i < 2; i++) {
        CameraSystem *system = &D_FE_0013F650[i];
        CameraSystemEntry *entry;

        system->fovX = D_FE_0013F638;
        entry = &system->entries[system->selected];
        system->fovY = D_FE_0013F63C;
        if (entry->update) {
            system->result = entry->update(&system->fovX, &system->fovY, i, entry->context);
        } else {
            system->result = 0;
        }
    }
    active = &D_FE_0013F650[g_cam_displaySystemID];
    g_cam_worldMat = *active->result;
    g_cam_HasBeenUpdated = 1;
    g_cam_updatedThisFrame = 1;
    CAMERA_SetFovX__Ff(active->fovX);
    D_FE_0013F63C = active->fovY;
    CAMERA_StoreThisFrameLastUpdatedFov__Fv();
}

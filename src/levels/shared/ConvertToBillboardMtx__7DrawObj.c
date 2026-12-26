/* ConvertToBillboardMtx__7DrawObj -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the matrix of a draw object towards the camera: the matrix is multiplied
 * by the inverse rotation of the view and keeps its own position.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AVec3 {
    u128 q;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct DrawObj {
    char pad_00[0x18];
    AMtx *mtx;                      /* 0x18 */
} DrawObj;

typedef struct Camera {
    char pad_000[0x100];
    AMtx view;                      /* 0x100 */
} Camera;

typedef struct McpGlobals {
    char pad_00000[0x1C094];
    Camera *camera;                 /* 0x1C094 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *p;                  /* 0x00 */
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern const AMtx _9AMtxConst$IDENTITY;
extern const AVec3 _10AVec3Const$ZERO;
extern AMtx *Transpose__4AMtx(AMtx *self);
extern void *Mul__4AMtxRC4AMtxT1(AMtx *self, const AMtx *a, const AMtx *b);

static __inline__ void SetRows(AMtx *out, AVec3 a, AVec3 b, AVec3 c, AVec3 d)
{
    out->row[0] = a;
    out->row[1] = b;
    out->row[2] = c;
    out->row[3] = d;
}

void ConvertToBillboardMtx__7DrawObj(DrawObj *self)
{
    AMtx old;
    AMtx view;
    AMtx *current = self->mtx;
    AMtx *mtx;
    const Camera *camera;

    old.row[0] = current->row[0];
    old.row[1] = current->row[1];
    old.row[2] = current->row[2];
    old.row[3] = current->row[3];
    SetRows(current, _9AMtxConst$IDENTITY.row[0], _9AMtxConst$IDENTITY.row[1], _9AMtxConst$IDENTITY.row[2], _9AMtxConst$IDENTITY.row[3]);
    mtx = self->mtx;
    camera = g_pMcpGlobals.p->camera;
    view.row[0] = camera->view.row[0];
    view.row[1] = camera->view.row[1];
    view.row[2] = camera->view.row[2];
    view.row[3] = camera->view.row[3];
    Transpose__4AMtx(&view);
    view.row[3] = _10AVec3Const$ZERO;
    Mul__4AMtxRC4AMtxT1(mtx, &old, &view);
    mtx->row[3] = old.row[3];
}

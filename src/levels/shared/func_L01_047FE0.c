/* func_L01_047FE0 -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the global objects of the module when the start-up code asks for
 * it: several vectors (0, 0, 0, 1), the texture of the loading screen, the
 * camera world matrices and the sound handles.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct AgxTexture {
    char pad_00[0x78];
} AgxTexture;

typedef struct McpLoading {
    char pad_000[0x280];
    AgxTexture texture; /* 0x280 */
} McpLoading;

/* One of 128 records that start with a vector. */
typedef struct Record {
    VEC4 position; /* 0x00 */
    char pad_10[0x20];
} Record;

typedef struct GlobalData {
    char pad_000[0x380];
    VEC4 field_380; /* 0x380 */
    char pad_390[0x20];
    VEC4 field_3B0; /* 0x3B0 */
    char pad_3C0[0x40];
    VEC4 field_400; /* 0x400 */
    char pad_410[0x20];
    VEC4 field_430; /* 0x430 */
    char pad_440[0x70];
    Record records[128]; /* 0x4B0 */
} GlobalData;

typedef struct Handle {
    unsigned int index; /* 0x00 */
    unsigned int id;    /* 0x04 */
} Handle;

extern VEC4 D_L01_002D5B48;
extern GlobalData D_L01_002D5BA0;
extern Handle D_L01_002D7BA0;
extern Handle D_L01_002D7BF0[1];
extern Handle g_globalSoundHandle[9];
extern McpLoading _10McpLoading$s_mcpLoadObj;
extern const MATRIX4 g_identityMatrix;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_artViewerCamWorldMat;
extern AgxTexture *__10AgxTexture(AgxTexture *self);

static __inline__ void Set(VEC4 *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

static __inline__ void ConstructRecords(Record *record, int last)
{
    int i;

    for (i = last; i != -1; i--) {
        Set(&record->position, 0.0f, 0.0f, 0.0f, 1.0f);
        record++;
    }
}

static __inline__ void ConstructHandle(Handle *self)
{
    self->index = 0;
    self->id = 0xFFFFFFFF;
}

static __inline__ void ConstructHandles(Handle *handle, int last)
{
    int i;

    for (i = last; i != -1; i--) {
        ConstructHandle(handle);
        handle++;
    }
}

static __inline__ void ConstructGlobalData(GlobalData *self)
{
    Set(&self->field_380, 0.0f, 0.0f, 0.0f, 1.0f);
    Set(&self->field_3B0, 0.0f, 0.0f, 0.0f, 1.0f);
    Set(&self->field_400, 0.0f, 0.0f, 0.0f, 1.0f);
    Set(&self->field_430, 0.0f, 0.0f, 0.0f, 1.0f);
    ConstructRecords(self->records, 127);
}

static __inline__ void ConstructMcpLoading(McpLoading *self)
{
    __10AgxTexture(&self->texture);
}

void func_L01_047FE0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Set(&D_L01_002D5B48, 0.0f, 0.0f, 0.0f, 1.0f);
        g_cam_worldMat = g_identityMatrix;
        ConstructGlobalData(&D_L01_002D5BA0);
        ConstructMcpLoading(&_10McpLoading$s_mcpLoadObj);
        ConstructHandle(&D_L01_002D7BA0);
        g_artViewerCamWorldMat = g_identityMatrix;
        ConstructHandles(D_L01_002D7BF0, 0);
        ConstructHandles(g_globalSoundHandle, 8);
    }
}

/* func_FE_0A7B08 -- 1476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static initialisation of the engine's core translation unit: the vector,
 * matrix and colour constants, the profiler and the zip file directory.
 */

typedef struct AVec2 { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef union AVec3 {
    u128 quad;
    struct { float x, y, z; } v;
} AVec3;
typedef struct AVec4 { float x, y, z, w; } __attribute__((aligned(16))) AVec4;
typedef struct AMtx { AVec3 x, y, z, w; } AMtx;
typedef struct AMtx33 { AVec3 x, y, z; } AMtx33;
typedef struct AMtx44 { AVec4 x, y, z, w; } AMtx44;
typedef struct ApeRGBA { unsigned char r, g, b, a; } ApeRGBA;
typedef struct ApeRandom { int unk_00; int unk_04; } ApeRandom;

typedef struct ProfileTime {
    long long unk_00;
    int unk_08;
} ProfileTime;

typedef struct ProfileHistory {
    int unk_00[16];
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4C;
} ProfileHistory;

typedef struct ProfileOutput {
    char unk_000[256];
    int unk_100;
    int unk_104;
    int unk_108;
    int unk_10C;
} ProfileOutput;

typedef struct ProfileEvent {
    char unk_00[64];
    int unk_40;
    ProfileTime unk_48;
    ProfileTime unk_58;
    ProfileTime unk_68;
    unsigned int unk_78;
    int unk_7C;
    char unk_80;
    int unk_84;
} ProfileEvent;

typedef struct ApeArrayFlags { unsigned int pool : 8; unsigned int options : 24; } ApeArrayFlags;

struct ApeAllocator;

typedef struct ApeArrayBase {
    void *data;
    unsigned short count;
    unsigned short capacity;
    ApeArrayFlags flags;
    unsigned short element_size;
    int unk_10;
} ApeArrayBase;

/* The free list of a class and the number of objects in each of its blocks. */
typedef struct ClassAllocator {
    void *list;
    unsigned int blockCount;
} ClassAllocator;

typedef struct ApeTBinMapBase {
    unsigned short unk_00;
    unsigned short unk_02;
    unsigned short unk_04;
    int unk_08;
    const void *unk_0C;
    void *unk_10;
    unsigned int unk_14 : 1;
    int unk_18;
} ApeTBinMapBase;

extern void Set__7ApeRGBAUcUcUcUc(ApeRGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int count, struct ApeAllocator *allocator, int clear);
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *map);

extern int _13ApeBaseObjMgr$s_inst;
extern int D_FE_00229210;
extern AVec2 _10AVec2Const$ONE;
extern AVec2 _10AVec2Const$ZERO;
extern AVec3 _10AVec3Const$ONE;
extern AVec3 _10AVec3Const$ZERO;
extern AVec3 _10AVec3Const$UNIT_X;
extern AVec3 _10AVec3Const$UNIT_Y;
extern AVec3 _10AVec3Const$UNIT_Z;
extern AVec3 _10AVec3Const$NEG_UNIT_X;
extern AVec3 _10AVec3Const$NEG_UNIT_Y;
extern AVec3 _10AVec3Const$NEG_UNIT_Z;
extern AVec4 _10AVec4Const$ONE;
extern AVec4 _10AVec4Const$ZERO;
extern AVec4 _10AQuatConst$ZERO;
extern AVec4 _10AQuatConst$IDENT;
extern AMtx _9AMtxConst$IDENTITY;
extern AMtx33 _11AMtx33Const$IDENTITY;
extern AMtx44 _11AMtx44Const$IDENTITY;
extern ApeRandom g_apeRandom;
extern ApeRGBA _12ApeRGBAConst$WHITE;
extern ApeRGBA _12ApeRGBAConst$BLACK;
extern ApeRGBA _12ApeRGBAConst$RED;
extern ApeRGBA _12ApeRGBAConst$GREEN;
extern ApeRGBA _12ApeRGBAConst$BLUE;
extern ApeRGBA _12ApeRGBAConst$PURPLE;
extern ApeRGBA _12ApeRGBAConst$ORANGE;
extern ApeRGBA _12ApeRGBAConst$GREY;
extern ApeRGBA _12ApeRGBAConst$YELLOW;
extern ProfileHistory _11ApeProfiler$s_history[256];
extern ProfileOutput _11ApeProfiler$s_shadowOutput[256];
extern ProfileTime _11ApeProfiler$s_startTime;
extern ProfileEvent _11ApeProfiler$s_event[256];
extern ApeArrayBase _10ApeZipFile$s_directoryList;
extern ClassAllocator _Q23IFF9ChunkDesc$s_Allocator;
extern ApeTBinMapBase _12ApeSplineMgr$s_map;
extern const char D_FE_001306E0[];

static __inline__ void AVec2_Init(AVec2 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

static __inline__ void AVec3_Init(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec4_Init(AVec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void AVec4_Copy(AVec4 *v, const AVec4 *other)
{
    v->x = other->x;
    v->y = other->y;
    v->z = other->z;
    v->w = other->w;
}

static __inline__ void AMtx_Init(AMtx *self, const AVec3 *x, const AVec3 *y, const AVec3 *z, const AVec3 *w)
{
    self->x.quad = x->quad;
    self->y.quad = y->quad;
    self->z.quad = z->quad;
    self->w.quad = w->quad;
}

static __inline__ void AMtx33_Init(AMtx33 *self, const AVec3 *x, const AVec3 *y, const AVec3 *z)
{
    self->x.quad = x->quad;
    self->y.quad = y->quad;
    self->z.quad = z->quad;
}

static __inline__ void AMtx44_Init(AMtx44 *self, const AVec4 *x, const AVec4 *y, const AVec4 *z, const AVec4 *w)
{
    AVec4_Copy(&self->x, x);
    AVec4_Copy(&self->y, y);
    AVec4_Copy(&self->z, z);
    AVec4_Copy(&self->w, w);
}

static __inline__ void AMtx_SetIdentity(AMtx *self)
{
    AVec3 x, y, z, w;
    AVec3_Init(&x, 1.0f, 0.0f, 0.0f);
    AVec3_Init(&y, 0.0f, 1.0f, 0.0f);
    AVec3_Init(&z, 0.0f, 0.0f, 1.0f);
    AVec3_Init(&w, 0.0f, 0.0f, 0.0f);
    AMtx_Init(self, &x, &y, &z, &w);
}

static __inline__ void AMtx33_SetIdentity(AMtx33 *self)
{
    AVec3 x, y, z;
    AVec3_Init(&x, 1.0f, 0.0f, 0.0f);
    AVec3_Init(&y, 0.0f, 1.0f, 0.0f);
    AVec3_Init(&z, 0.0f, 0.0f, 1.0f);
    AMtx33_Init(self, &x, &y, &z);
}

static __inline__ void AMtx44_SetIdentity(AMtx44 *self)
{
    AVec4 x, y, z, w;
    AVec4_Init(&x, 1.0f, 0.0f, 0.0f, 0.0f);
    AVec4_Init(&y, 0.0f, 1.0f, 0.0f, 0.0f);
    AVec4_Init(&z, 0.0f, 0.0f, 1.0f, 0.0f);
    AVec4_Init(&w, 0.0f, 0.0f, 0.0f, 0.0f);
    AMtx44_Init(self, &x, &y, &z, &w);
}

static __inline__ void ProfileTime_Init(ProfileTime *self)
{
    self->unk_00 = 0;
    self->unk_08 = 0;
}

static __inline__ void ProfileHistory_Init(ProfileHistory *self)
{
    self->unk_40 = 0;
    self->unk_44 = 0;
    self->unk_48 = 0;
    self->unk_4C = 0;
}

static __inline__ void ProfileOutput_Init(ProfileOutput *self)
{
    self->unk_100 = 0;
    self->unk_104 = 0;
    self->unk_108 = 0;
    self->unk_10C = 0;
}

static __inline__ void ProfileEvent_Init(ProfileEvent *self)
{
    self->unk_40 = 0;
    ProfileTime_Init(&self->unk_48);
    ProfileTime_Init(&self->unk_58);
    ProfileTime_Init(&self->unk_68);
    self->unk_78 = -1;
    self->unk_7C = 0;
    self->unk_80 = 0;
    self->unk_84 = 0;
}

static __inline__ void ApeArrayBase_Init(ApeArrayBase *self)
{
    ApeArrayFlags flags;

    flags.pool = 0;
    flags.options = 0;
    self->data = 0;
    self->count = 0;
    self->capacity = 0;
    self->flags = flags;
    self->unk_10 = 0;
}

static __inline__ void ApeTArray_Init(ApeArrayBase *self, unsigned int count)
{
    ApeArrayBase_Init(self);
    self->element_size = 4;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(self, count, 0, 0);
}

static __inline__ void ClassAllocator_Init(ClassAllocator *self, unsigned int blockCount)
{
    self->list = 0;
    self->blockCount = blockCount;
}

static __inline__ void ApeSplineMap_Init(ApeTBinMapBase *self)
{
    self->unk_00 = 0;
    self->unk_02 = 32;
    self->unk_04 = 8;
    self->unk_08 = 0;
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_10 = BucketAlloc__6ApeMemUi(256);
    self->unk_0C = D_FE_001306E0;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(self);
}

void func_FE_0A7B08(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        _13ApeBaseObjMgr$s_inst = 0;
        D_FE_00229210 = 0;
        AVec2_Init(&_10AVec2Const$ONE, 1.0f, 1.0f);
        AVec2_Init(&_10AVec2Const$ZERO, 0.0f, 0.0f);
        AVec3_Init(&_10AVec3Const$ONE, 1.0f, 1.0f, 1.0f);
        AVec3_Init(&_10AVec3Const$ZERO, 0.0f, 0.0f, 0.0f);
        AVec3_Init(&_10AVec3Const$UNIT_X, 1.0f, 0.0f, 0.0f);
        AVec3_Init(&_10AVec3Const$UNIT_Y, 0.0f, 1.0f, 0.0f);
        AVec3_Init(&_10AVec3Const$UNIT_Z, 0.0f, 0.0f, 1.0f);
        AVec3_Init(&_10AVec3Const$NEG_UNIT_X, -1.0f, 0.0f, 0.0f);
        AVec3_Init(&_10AVec3Const$NEG_UNIT_Y, 0.0f, -1.0f, 0.0f);
        AVec3_Init(&_10AVec3Const$NEG_UNIT_Z, 0.0f, 0.0f, -1.0f);
        AVec4_Init(&_10AVec4Const$ONE, 1.0f, 1.0f, 1.0f, 1.0f);
        AVec4_Init(&_10AVec4Const$ZERO, 0.0f, 0.0f, 0.0f, 0.0f);
        AVec4_Init(&_10AQuatConst$ZERO, 0.0f, 0.0f, 0.0f, 0.0f);
        AVec4_Init(&_10AQuatConst$IDENT, 0.0f, 0.0f, 0.0f, 1.0f);
        AMtx_SetIdentity(&_9AMtxConst$IDENTITY);
        AMtx33_SetIdentity(&_11AMtx33Const$IDENTITY);
        AMtx44_SetIdentity(&_11AMtx44Const$IDENTITY);
        g_apeRandom.unk_04 = 0;
        g_apeRandom.unk_00 = 0;
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$WHITE, 255, 255, 255, 255);
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$BLACK, 0, 0, 0, 0);
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$RED, 255, 0, 0, 255);
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$GREEN, 0, 255, 0, 255);
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$BLUE, 0, 0, 255, 255);
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$PURPLE, 160, 32, 240, 255);
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$ORANGE, 255, 165, 0, 255);
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$GREY, 64, 64, 64, 255);
        Set__7ApeRGBAUcUcUcUc(&_12ApeRGBAConst$YELLOW, 255, 255, 0, 255);
        {
            ProfileHistory *element = _11ApeProfiler$s_history;
            int left = 255;
            do {
                ProfileHistory_Init(element);
                element++;
                left--;
            } while (left != -1);
        }
        {
            ProfileOutput *element = _11ApeProfiler$s_shadowOutput;
            int left = 255;
            do {
                ProfileOutput_Init(element);
                element++;
                left--;
            } while (left != -1);
        }
        ProfileTime_Init(&_11ApeProfiler$s_startTime);
        {
            ProfileEvent *element = _11ApeProfiler$s_event;
            int left = 255;
            do {
                ProfileEvent_Init(element);
                element++;
                left--;
            } while (left != -1);
        }
        ApeTArray_Init(&_10ApeZipFile$s_directoryList, 0);
        ClassAllocator_Init(&_Q23IFF9ChunkDesc$s_Allocator, 256);
        ApeSplineMap_Init(&_12ApeSplineMgr$s_map);
    }
}

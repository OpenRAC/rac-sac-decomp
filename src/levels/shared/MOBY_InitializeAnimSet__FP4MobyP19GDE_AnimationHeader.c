/* MOBY_InitializeAnimSet__FP4MobyP19GDE_AnimationHeader -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the animation state of a moby and attaches the animation header of
 * its model library, or an empty default header when the library has none.
 * As in the retail code, the header of the library is tested for null although the
 * value it would replace is still null.
 */

/* Object table of the engine: 0x18 returns the object's name. */
typedef struct NameVtbl {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short nameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} NameVtbl;

typedef struct GeomInst {
    char pad_00[0xC];
    NameVtbl *vtbl;                         /* 0x0C */
} GeomInst;

/* Sorted map from hash to pointer, with the last probed index. */
typedef struct MapEntry {
    unsigned int key;                       /* 0x00 */
    void *value;                            /* 0x04 */
} MapEntry;

typedef struct HashMap {
    char pad_00[0x10];
    MapEntry *items;                        /* 0x10 */
    int flags;                              /* 0x14 */
    int f18;                                /* 0x18 */
    int current;                            /* 0x1C */
} HashMap;

typedef struct GDE_AnimationHeader {
    void *anims;                            /* 0x00 */
    int unk_04;
    unsigned char count;                    /* 0x08 */
} GDE_AnimationHeader;

typedef struct AnimLibrary {
    int unk_00;
    HashMap anims;                          /* 0x04 */
    GDE_AnimationHeader *header;            /* 0x24 */
} AnimLibrary;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
    char pad_14[0xB4];
    int count;                              /* 0xC8 */
    GDE_AnimationHeader *header;            /* 0xCC */
    int unk_D0;                             /* 0xD0 */
    char pad_D4[8];
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                         /* 0x48 */
    GeomInst *inst;                         /* 0x4C */
} Moby;

extern unsigned char D_L01_00254FE4;
extern GDE_AnimationHeader D_L01_0031C648;
extern char D_L01_0031C658[0x40];
extern HashMap _19ApeAnimationLibrary$m_library;

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(HashMap *map, const unsigned int *key, int *index);
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ unsigned char SelectLibrary(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ int HasLibrary(unsigned int hash)
{
    return SelectLibrary(&_19ApeAnimationLibrary$m_library, &hash);
}

static __inline__ const char *InstName(GeomInst *inst)
{
    return inst->vtbl->getName((char *)inst + inst->vtbl->nameDelta);
}

/* Keeps the current header when the library has none. */
static __inline__ void SetHeader(GDE_AnimationHeader **out, GDE_AnimationHeader *header)
{
    if (header != 0) {
        *out = header;
    }
}

/* The header shared by all models without animations, built on first use. */
static __inline__ GDE_AnimationHeader *DefaultHeader(void)
{
    if (!D_L01_00254FE4) {
        D_L01_0031C648.count = 1;
        D_L01_0031C648.anims = D_L01_0031C658;
        memset(D_L01_0031C658, 0, sizeof(D_L01_0031C658));
        D_L01_00254FE4 = 1;
    }
    return &D_L01_0031C648;
}

void MOBY_InitializeAnimSet__FP4MobyP19GDE_AnimationHeader(Moby *self, GDE_AnimationHeader *unused)
{
    if (self->anim != 0 && self->inst != 0) {
        GDE_AnimationHeader *header;
        unsigned int hash;

        memset(self->anim, 0, sizeof(*self->anim));
        header = 0;
        hash = GenerateHash32__7ApeHashPCc(InstName(self->inst));
        if (HasLibrary(hash)) {
            AnimLibrary *library = GetAnimationLibrary__19ApeAnimationLibraryUi(hash);

            if (library != 0) {
                SetHeader(&header, library->header);
            }
        }
        if (header == 0) {
            header = DefaultHeader();
        }
        self->anim->count = header->count;
        self->anim->speed = 1.0f;
        self->anim->header = header;
        self->anim->unk_D0 = 0;
    }
}

/* Arena2CartKnives_Spawn__FP4VEC3 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates knives of a random form at a position, with the axes of the
 * identity matrix, and sets their scale to 6.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
    char pad_34[0x17];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct KnivesState {
    float scale;                    /* 0x00 */
} KnivesState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
} Moby;

extern MobyType *D_L09_00292B80;
extern const MATRIX4 g_identityMatrix;
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix,
                                                int flag);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

/* Matrix with the axes of another one and its own position. */
static __inline__ void SetPlaced(MATRIX4 *out, const MATRIX4 *axes, const VEC3 *pos)
{
    out->forward.x = axes->forward.x;
    out->forward.y = axes->forward.y;
    out->forward.z = axes->forward.z;
    out->forward.w = axes->forward.w;
    out->right.x = axes->right.x;
    out->right.y = axes->right.y;
    out->right.z = axes->right.z;
    out->right.w = axes->right.w;
    out->up.x = axes->up.x;
    out->up.y = axes->up.y;
    out->up.z = axes->up.z;
    out->up.w = axes->up.w;
    out->pos.w = axes->pos.w;
    out->pos.x = pos->x;
    out->pos.y = pos->y;
    out->pos.z = pos->z;
}

Moby *Arena2CartKnives_Spawn__FP4VEC3(VEC3 *pos)
{
    unsigned char form = RandomInt(4);
    unsigned int id = D_L09_00292B80->forms[form].id;
    MATRIX4 matrix;
    Moby *knives;

    SetPlaced(&matrix, &g_identityMatrix, pos);
    knives = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x1CE3049C, id, &matrix, 0);
    if (knives != 0) {
        KnivesState *state = knives->state;

        state->scale = 6.0f;
    }
    return knives;
}

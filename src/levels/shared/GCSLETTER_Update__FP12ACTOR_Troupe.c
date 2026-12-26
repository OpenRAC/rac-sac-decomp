/* GCSLETTER_Update__FP12ACTOR_Troupe -- 808 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the state callback of every letter in the troupe and places it, enters the
 * living ones in the collision grid, and breaks and takes back the dead ones.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSLETTER_Actor {
    struct GCSLETTER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[0x64];
    MATRIX43 basis;                         /* 0x06C */
    MATRIX43 local;                         /* 0x09C */
    MATRIX43 world;                         /* 0x0CC */
    unsigned char flags;                    /* 0x0FC */
    char pad_0FD[0x137];
    float scale;                            /* 0x234 */
    float timer;                            /* 0x238 */
    float health;                           /* 0x23C */
    int field_240;                          /* 0x240 */
    void *config;                           /* 0x244 */
    void *collider;                         /* 0x248 */
} GCSLETTER_Actor;

typedef struct ActorList {
    GCSLETTER_Actor *head;                  /* 0x00 */
    GCSLETTER_Actor *free;                  /* 0x04 */
} ActorList;

typedef struct ActorGroup {
    struct ActorGroup *next;                /* 0x00 */
    char pad_04[8];
    ActorList *actors;                      /* 0x0C */
    int count;                              /* 0x10 */
} ActorGroup;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorGroup *groups;                     /* 0x08 */
} ACTOR_Troupe;

typedef struct StateEntry {
    char pad_00[0x10];
    void (*update)(GCSLETTER_Actor *actor); /* 0x10 */
    int unk_14[2];
} StateEntry;

typedef struct StateTable {
    const StateEntry *states;               /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

typedef struct Frag {
    char pad_00[0x68];
} Frag;

typedef struct LetterTroupe {
    char pad_00[0x18];
    Frag *fragments;                        /* 0x18 */
    int fragmentCount;                      /* 0x1C */
} LetterTroupe;

typedef struct GridEntry {
    VEC3 position;                          /* 0x00 */
    float radius;                           /* 0x0C */
    int mask;                               /* 0x10 */
    void *collider;                         /* 0x14 */
} GridEntry;

typedef struct GridCell {
    GridEntry *entries;                     /* 0x00 */
    int count;                              /* 0x04 */
} GridCell;

typedef struct World {
    char pad_00[0x78];
    MATRIX43 camera;                        /* 0x78 */
    char pad_A8[0xC8];
    GridCell *cells;                        /* 0x170 */
} World;

extern StateTable D_L24_0025B800;
extern LetterTroupe D_L24_003A484C;
extern World g_gcs_world;

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(Frag *troupe, const MATRIX43 *m, float scale, int trail);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, void *sound, unsigned char loop, unsigned char force);
extern void GCSLETTER_DestroyActor__FP15GCSLETTER_Actor(GCSLETTER_Actor *actor);

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

/* Fills an entry of the collision grid. */
static __inline__ void SetEntry(GridEntry *entry, const VEC3 *pos, float radius, void *collider, int mask)
{
    entry->position = *pos;
    entry->radius = radius;
    entry->mask = mask;
    entry->collider = collider;
}

/* Enters a sphere in the cell of the collision grid that holds its centre. */
static __inline__ void AddToGrid(const VEC3 *pos, float radius, void *collider, int mask)
{
    float x = VEC_Dot(pos, &g_gcs_world.camera.row[0]);
    float y = VEC_Dot(pos, &g_gcs_world.camera.row[1]);
    int column = (int)((x - -96.0f) * (1.0f / 12.0f));
    int line = (int)((y - -48.0f) * (1.0f / 12.0f));
    int outside = (column < 0 || column >= 16) | (line < 0) | (line >= 8);

    if (!outside) {
        int index = line * 16 + column;
        GridCell *cell = &g_gcs_world.cells[index];

        if (cell->count < 64) {
            SetEntry(&cell->entries[cell->count], pos, radius, collider, mask);
            cell->count++;
        }
    }
}

static __inline__ void UpdateState(GCSLETTER_Actor *actor)
{
    const StateEntry *entry = &D_L24_0025B800.states[actor->state];

    if (entry->update != 0)
        entry->update(actor);
}

/* Throws the fragments of a broken letter. */
static __inline__ void EmitFrags(const MATRIX43 *m, float scale, int trail)
{
    Frag *frag = D_L24_003A484C.fragments;
    Frag *last = frag + D_L24_003A484C.fragmentCount;

    for (; frag != last; frag++)
        GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(frag, m, scale, trail);
}

void GCSLETTER_Update__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    ActorGroup *group;

    for (group = self->groups; group != 0; group = group->next) {
        ActorList *list = group->actors;
        int count = group->count;
        GCSLETTER_Actor *previous = (GCSLETTER_Actor *)list;
        GCSLETTER_Actor *actor;
        GCSLETTER_Actor *next;

        for (actor = list->head; actor != 0; actor = next) {
            MATRIX43 matrix;
            float scale;
            float radius;

            next = actor->next;
            actor->timer -= 1.0f;
            UpdateState(actor);
            scale = actor->scale;
            MatrixMul__FP8MATRIX43PC8MATRIX43T1(&matrix, &actor->local, &actor->basis);
            MatrixScale(&actor->world, &matrix, actor->scale);
            radius = scale * 1.5f;
            if (actor->health <= 0.0f) {
                if (actor->flags & 1)
                    goto retire;
                goto kill;
            }
            AddToGrid(&actor->world.row[3], radius, &actor->collider, 31);
            previous = actor;
            continue;
        kill:
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &actor->world.row[3]);
            EmitFrags(&matrix, scale, -1);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(13, &actor->world.row[3], 0, 0, 0);
        retire:
            GCSLETTER_DestroyActor__FP15GCSLETTER_Actor(actor);
            count--;
            previous->next = next;
            actor->next = list->free;
            list->free = actor;
        }
        group->count = count;
    }
}

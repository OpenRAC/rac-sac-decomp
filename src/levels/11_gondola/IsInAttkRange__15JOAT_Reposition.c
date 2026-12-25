/* IsInAttkRange__15JOAT_Reposition -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compares the distance to the target with the range of the coming attack: 0 inside it, 1 too
 * close, 2 too far. The margin around the range shrinks to a third unless the range
 * result kept in the move is 0.
 */

typedef struct VEC3 {
    float x;                                    /* 0x0 */
    float y;                                    /* 0x4 */
    float z;                                    /* 0x8 */
} VEC3;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex;                   /* 0x2A4 */
} PLAYER;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                                   /* 0x30 */
} Moby;

typedef struct JoatMove {
    int move;                                   /* 0x00 */
    int range;                                  /* 0x04 */
    float unk_08;                               /* 0x08 */
    unsigned char ready;                        /* 0x0C */
    int punchDelay;                             /* 0x10 */
} JoatMove;

typedef struct StateContext {
    char pad_00[0xC];
    JoatMove *move;                             /* 0x0C */
    Moby *moby;                                 /* 0x10 */
} StateContext;

typedef struct JOAT_Reposition {
    void *next;                                 /* 0x00 */
    StateContext *context;                      /* 0x04 */
    const void *vtable;                         /* 0x08 */
    unsigned char enabled;                      /* 0x0C */
} JOAT_Reposition;

typedef struct AttkConfig {
    float minRange;                             /* 0x00 */
    float maxRange;                             /* 0x04 */
    float margin;                               /* 0x08 */
} AttkConfig;

extern PLAYER *g_pActivePlayer;
extern AttkConfig *GetAttkConfig__15JOAT_Reposition(JOAT_Reposition *self);
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int index, const VEC3 *pos);

int IsInAttkRange__15JOAT_Reposition(JOAT_Reposition *self)
{
    JoatMove *move = self->context->move;
    Moby *moby = self->context->moby;
    PLAYER *player = g_pActivePlayer;
    AttkConfig *config = GetAttkConfig__15JOAT_Reposition(self);
    float margin = config->margin;
    float distSq, nearest, farthest;

    if (move->range != 0)
        margin *= 0.333f;
    distSq = ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(player->targetIndex, &moby->pos);
    nearest = config->minRange - margin;
    farthest = config->maxRange + margin;
    if (distSq > farthest * farthest)
        return 2;
    if (distSq < nearest * nearest)
        return 1;
    return 0;
}

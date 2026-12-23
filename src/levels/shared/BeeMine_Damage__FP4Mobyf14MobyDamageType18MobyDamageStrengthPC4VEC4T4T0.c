/* BeeMine_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a hit on the mine: when the bee mine glove strikes a waiting mine, the
 * mine leaves its target and flies off where the glove's owner is aiming.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct PLAYER;

typedef struct BeeMineNode {
    struct BeeMineNode *next;   /* 0x00 */
    char pad_04[0x10];
    struct BeeMineNode *prev;   /* 0x14 */
} BeeMineNode;

typedef struct BeeMineState {
    char pad_00[4];
    BeeMineNode node;           /* 0x04 */
    char pad_1C[0x20];
    VEC3 direction;             /* 0x3C */
    char pad_48[0x298];
    int unk_2E0;                /* 0x2E0 */
    char pad_2E4[0x18];
    unsigned char jetStarted;   /* 0x2FC */
    char pad_2FD[3];
    unsigned char unk_300;      /* 0x300 */
} BeeMineState;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44;
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    BeeMineState *state;        /* 0x58 */
} Moby;

extern struct PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(struct PLAYER *player);
extern void BeeMine_StopBuzzSound__FP4Moby(Moby *self);

static __inline__ void Unlink(BeeMineNode *node)
{
    if (node->prev) {
        node->prev->next = node->next;
        if (node->next)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int BeeMine_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *attacker)
{
    BeeMineState *state = self->state;

    if (attacker && attacker->type->id == 0x9707D8E6 && self->mode == 4 && !state->unk_300) {
        Unlink(&state->node);
        CopyVec3(&state->direction,
                 (const VEC3 *)&PLAYER_GetAimMatrix__FP6PLAYER(MOBY_GetOwner__FPC4Moby(attacker))->row[2]);
        self->mode = 1;
        state->unk_2E0 = 0;
        state->jetStarted = 0;
        BeeMine_StopBuzzSound__FP4Moby(self);
    }
    return 0;
}

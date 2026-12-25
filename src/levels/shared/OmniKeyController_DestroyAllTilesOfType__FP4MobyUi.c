/* OmniKeyController_DestroyAllTilesOfType__FP4MobyUi -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes every tile of one kind from the stacks: the tiles behind a removed one
 * move up by one place and each place that changes gives off particles.
 */

typedef struct OmniKeyParams {
    int nStacks;                /* 0x00 */
    int nProngs;                /* 0x04 */
} OmniKeyParams;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct OmniKeyTile {
    unsigned int kind;          /* 0x00 */
    VEC2 pos;                   /* 0x04 */
    unsigned char landed;       /* 0x0C */
    char pad_0D[3];
    int timer;                  /* 0x10 */
    char pad_14[4];
} OmniKeyTile;

typedef struct OmniKeyStack {
    int height;                 /* 0x00 */
    int count;                  /* 0x04 */
    OmniKeyTile tiles[9];       /* 0x08 */
    int pairMatches;            /* 0xE0 */
} OmniKeyStack;

typedef struct OmniKeyData {
    char pad_000[0x2B8];
    OmniKeyStack stacks[9];     /* 0x2B8 */
} OmniKeyData;

typedef struct Moby {
    char pad_00[0x54];
    OmniKeyParams *params;      /* 0x54 */
    OmniKeyData *data;          /* 0x58 */
} Moby;

extern void OmniKeyController_SpawnParticles__FPC4VEC216ParticleTextures(const VEC2 *pos, int texture);

void OmniKeyController_DestroyAllTilesOfType__FP4MobyUi(Moby *self, unsigned int kind)
{
    OmniKeyParams *params = self->params;
    OmniKeyData *data = self->data;
    int i;
    int j;
    int k;

    for (i = 0; i < params->nStacks; i++) {
        OmniKeyStack *stack = &data->stacks[i];

        for (j = 0; j < stack->count; j++) {
            if ((stack->tiles + j)->kind == kind) {
                for (k = j; k < stack->count - 1; k++) {
                    OmniKeyController_SpawnParticles__FPC4VEC216ParticleTextures(&stack->tiles[k].pos, kind);
                    stack->tiles[k] = stack->tiles[k + 1];
                    stack->tiles[k].landed = 0;
                }
                j--;
                stack->count--;
            }
        }
    }
}

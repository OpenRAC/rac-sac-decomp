/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/15_giant_clank_metalis/LEVEL_15_0FDC68.c
 */

/* Attaches the ring entry to its target and initializes its two positions. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    int word0C;
    int word10;
    int word14;
} Motion;

typedef struct {
    char *target;
    Motion motion;
    Vec3 previous;
} Entry;

extern Vec3 D_L24_269188;

void GCSENEMY_BankMotorReset__FP30GCSENEMY_BankMotorInstanceDataPC24GCSENEMY_BankMotorConfig(char *handle, char *target)
{
    Entry *entry = (Entry *)handle;
    Motion *motion = &entry->motion;

    entry->target = target;
    entry->previous = D_L24_269188;
    motion->position = entry->previous;
    motion->word14 = 0;
    motion->word10 = 0;
    motion->word0C = 0;
}

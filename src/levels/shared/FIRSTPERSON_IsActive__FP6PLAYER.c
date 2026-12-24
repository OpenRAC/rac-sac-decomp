/* FIRSTPERSON_IsActive__FP6PLAYER -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the first person view of the player is in use: its mode is neither of
 * the two inactive ones. The result is kept as a one-byte truth value before it is returned,
 * which the retail code shows as an extra copy.
 */

typedef struct PLAYER {
    char pad_000[0x61C];
    int viewMode;                   /* 0x61C */
} PLAYER;

/* A one-byte truth value. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsNotMode(int mode, int id)
{
    return mode != id;
}

int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *self)
{
    int mode = self->viewMode;
    Bool active;

    active.value = IsNotMode(mode, 5) && IsNotMode(mode, 4);
    return active.value;
}

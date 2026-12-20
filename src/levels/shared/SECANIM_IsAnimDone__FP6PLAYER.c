/* SECANIM_IsAnimDone__FP6PLAYER -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the player's secondary animation whether it has finished, through
 * the animation object's virtual query. Returns 0 when there is no
 * animation object.
 */

struct PLAYER;

/* Vtable slice: 0x68 = short this-adjustment, 0x6C = done query. */
struct SecAnimVtable {
    unsigned char pad_00[0x68];
    short adjust;
    int (*isDone)(void *self);
};

/* Animation object: 0x00 = base for the query, 0x28 = vtable. */
struct SecAnimObject {
    unsigned char pad_00[0x28];
    const struct SecAnimVtable *vtable;
};

struct SecAnimRoot {
    unsigned char pad_00[0xC0];
    struct SecAnimObject *anim;
};

struct SecAnimHolder {
    unsigned char pad_00[0x48];
    struct SecAnimRoot *root;
};

/* struct PLAYER: 0x260 = animation holder. */
struct PLAYER {
    unsigned char pad_000[0x260];
    struct SecAnimHolder *holder;
};

int SECANIM_IsAnimDone__FP6PLAYER(struct PLAYER *player)
{
    struct SecAnimObject *anim = player->holder->root->anim;

    if (anim != 0) {
        unsigned char *base = (unsigned char *)anim + 4;
        const struct SecAnimVtable *vtable = anim->vtable;
        return vtable->isDone(base + vtable->adjust);
    }
    return 0;
}

/* Begin__18BoltThief_BoltBomb -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the two values of the bomb throw and enters the shared fire state.
 */

typedef struct BoltThief_BoltBomb {
    char pad_00[0x18];
    int unk_18;
    float unk_1C;
} BoltThief_BoltBomb;

extern void Begin__22FireProjectileWithTurn(BoltThief_BoltBomb *self);

void Begin__18BoltThief_BoltBomb(BoltThief_BoltBomb *self)
{
    self->unk_18 = 0;
    self->unk_1C = 0.1f;
    Begin__22FireProjectileWithTurn(self);
}

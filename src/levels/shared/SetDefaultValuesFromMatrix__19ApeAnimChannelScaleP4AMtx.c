/* SetDefaultValuesFromMatrix__19ApeAnimChannelScaleP4AMtx -- 12 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    char pad[0x30];
    u128 row3;
} AMtx;

typedef struct ApeAnimChannelScale {
    char pad[0x40];
    u128 def;
} ApeAnimChannelScale;

void SetDefaultValuesFromMatrix__19ApeAnimChannelScaleP4AMtx(
    ApeAnimChannelScale *this, AMtx *m)
{
    this->def = m->row3;
}

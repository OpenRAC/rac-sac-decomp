/* GCS_AddRockets__Fi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an amount to the ship's rocket count, capped at 15, and returns
 * the change that was actually applied.
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1743B8.c.
 */

typedef struct GcsShipRockets {
    char pad_000[0x1EC];
    int rockets;                /* 0x1EC */
} GcsShipRockets;

extern GcsShipRockets g_gcship;

int GCS_AddRockets__Fi(int amount)
{
    int old = g_gcship.rockets;
    int next = old + amount;

    g_gcship.rockets = next;
    if (next > 15)
        g_gcship.rockets = 15;
    return g_gcship.rockets - old;
}

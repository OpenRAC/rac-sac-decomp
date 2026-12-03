extern unsigned char D_FE_1B2A90[];

void GAMEMAP_EnableLevelMap__FUib(unsigned int level, int enabled)
{
    unsigned char *map_enabled = &D_FE_1B2A90[level];
    if (enabled != 0) {
        *map_enabled = 1;
        return;
    }
    *map_enabled = 0;
}

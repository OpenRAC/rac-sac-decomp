/* Look up the zlib message associated with the status code. */

extern const char *const D_FE_13DB90[];

const char *zError(int status)
{
    return D_FE_13DB90[2 - status];
}

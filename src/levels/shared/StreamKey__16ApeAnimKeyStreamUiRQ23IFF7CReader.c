/* StreamKey__16ApeAnimKeyStreamUiRQ23IFF7CReader -- 1348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one animation key from an IFF reader into the key table of the
 * stream, field by field, in the layout given by the type of the stream.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct CReader CReader;

typedef union AVec3 {
    float f[4];
    u128 q;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct ApeQuat48 {
    short x;
    short y;
    short z;
} ApeQuat48;

typedef struct ApeFloatKey {
    float m_time; /* 0x00 */
    float m_data; /* 0x04 */
} ApeFloatKey;

typedef struct ApeVecKey {
    float m_time;   /* 0x00 */
    float m_vec[3]; /* 0x04 */
} ApeVecKey;

typedef struct ApeQuatKey {
    float m_time;    /* 0x00 */
    float m_quat[4]; /* 0x04 */
} ApeQuatKey;

typedef struct ApeQuat48Key {
    unsigned short m_time; /* 0x00 */
    ApeQuat48 m_quat;      /* 0x02 */
} ApeQuat48Key;

typedef struct ApeWaveKey {
    float m_offset[3];    /* 0x00 */
    float m_amplitude[3]; /* 0x0C */
    float m_period[3];    /* 0x18 */
    float m_phase[3];     /* 0x24 */
} ApeWaveKey;

typedef struct ApeMatrixKey {
    float m_time;  /* 0x00 */
    AMtx m_matrix; /* 0x10 */
} ApeMatrixKey;

typedef struct ApeVecTime16Key {
    unsigned short m_time; /* 0x00 */
    float m_vec[3];        /* 0x04 */
} ApeVecTime16Key;

typedef struct ApeVec16Key {
    unsigned short m_time;   /* 0x00 */
    unsigned short m_vec[3]; /* 0x02 */
} ApeVec16Key;

typedef struct ApeVec8Key {
    unsigned char m_time;   /* 0x00 */
    unsigned char m_vec[3]; /* 0x01 */
} ApeVec8Key;

typedef struct ApeAnimKeyStream {
    unsigned int m_type; /* 0x00 */
    char pad_04[0x10];   /* 0x04 */
    void *m_table;       /* 0x14 */
} ApeAnimKeyStream;

extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern int Read__Q23IFF7CReaderRUsPCc(CReader *reader, unsigned short *value, const char *name);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern const char D_FE_0012DB58[]; /* "m_time" */
extern const char D_FE_0012DB60[]; /* "m_data" */
extern const char D_FE_0012DB68[]; /* "m_vec[0]" */
extern const char D_FE_0012DB78[]; /* "m_vec[1]" */
extern const char D_FE_0012DB88[]; /* "m_vec[2]" */
extern const char D_FE_0012DB98[]; /* "m_quat[0]" */
extern const char D_FE_0012DBA8[]; /* "m_quat[1]" */
extern const char D_FE_0012DBB8[]; /* "m_quat[2]" */
extern const char D_FE_0012DBC8[]; /* "m_quat[3]" */
extern const char D_FE_0012DBD8[]; /* "quat[0]" */
extern const char D_FE_0012DBE0[]; /* "quat[1]" */
extern const char D_FE_0012DBE8[]; /* "quat[2]" */
extern const char D_FE_0012DBF0[]; /* "m_offset[0]" */
extern const char D_FE_0012DC00[]; /* "m_offset[1]" */
extern const char D_FE_0012DC10[]; /* "m_offset[2]" */
extern const char D_FE_0012DC20[]; /* "m_amplitude[0]" */
extern const char D_FE_0012DC30[]; /* "m_amplitude[1]" */
extern const char D_FE_0012DC40[]; /* "m_amplitude[2]" */
extern const char D_FE_0012DC50[]; /* "m_period[0]" */
extern const char D_FE_0012DC60[]; /* "m_period[1]" */
extern const char D_FE_0012DC70[]; /* "m_period[2]" */
extern const char D_FE_0012DC80[]; /* "m_phase[0]" */
extern const char D_FE_0012DC90[]; /* "m_phase[1]" */
extern const char D_FE_0012DCA0[]; /* "m_phase[2]" */
extern const char D_FE_0012DCB0[]; /* "m_matrix[0][0]" */
extern const char D_FE_0012DCC0[]; /* "m_matrix[0][1]" */
extern const char D_FE_0012DCD0[]; /* "m_matrix[0][2]" */
extern const char D_FE_0012DCE0[]; /* "m_matrix[1][0]" */
extern const char D_FE_0012DCF0[]; /* "m_matrix[1][1]" */
extern const char D_FE_0012DD00[]; /* "m_matrix[1][2]" */
extern const char D_FE_0012DD10[]; /* "m_matrix[2][0]" */
extern const char D_FE_0012DD20[]; /* "m_matrix[2][1]" */
extern const char D_FE_0012DD30[]; /* "m_matrix[2][2]" */
extern const char D_FE_0012DD40[]; /* "m_matrix[3][0]" */
extern const char D_FE_0012DD50[]; /* "m_matrix[3][1]" */
extern const char D_FE_0012DD60[]; /* "m_matrix[3][2]" */
extern const AMtx _9AMtxConst$IDENTITY;

/* Address of a key in the table of the stream; the key size depends on its type. */
#define KEY_AT(stream, type, index) \
    ((type *)((index) * sizeof(type) + (unsigned int)(stream)->m_table))

static __inline__ int ReadShort(CReader *reader, short *value, const char *name)
{
    return Read__Q23IFF7CReaderRUsPCc(reader, (unsigned short *)value, name);
}

void StreamKey__16ApeAnimKeyStreamUiRQ23IFF7CReader(ApeAnimKeyStream *self, unsigned int index, CReader *reader)
{
    switch (self->m_type) {
    case 0: {
        ApeFloatKey *key = KEY_AT(self, ApeFloatKey, index);

        Read__Q23IFF7CReaderRfPCc(reader, &key->m_time, D_FE_0012DB58);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_data, D_FE_0012DB60);
        break;
    }
    case 1: {
        ApeVecKey *key = KEY_AT(self, ApeVecKey, index);

        Read__Q23IFF7CReaderRfPCc(reader, &key->m_time, D_FE_0012DB58);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_vec[0], D_FE_0012DB68);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_vec[1], D_FE_0012DB78);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_vec[2], D_FE_0012DB88);
        break;
    }
    case 2: {
        ApeQuatKey *key = KEY_AT(self, ApeQuatKey, index);

        Read__Q23IFF7CReaderRfPCc(reader, &key->m_time, D_FE_0012DB58);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_quat[0], D_FE_0012DB98);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_quat[1], D_FE_0012DBA8);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_quat[2], D_FE_0012DBB8);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_quat[3], D_FE_0012DBC8);
        break;
    }
    case 3: {
        ApeQuat48Key *key = KEY_AT(self, ApeQuat48Key, index);
        ApeQuat48 quat = key->m_quat;

        Read__Q23IFF7CReaderRUsPCc(reader, &key->m_time, D_FE_0012DB58);
        ReadShort(reader, &quat.x, D_FE_0012DBD8);
        ReadShort(reader, &quat.y, D_FE_0012DBE0);
        ReadShort(reader, &quat.z, D_FE_0012DBE8);
        key->m_quat = quat;
        break;
    }
    case 4: {
        ApeWaveKey *key = KEY_AT(self, ApeWaveKey, index);

        Read__Q23IFF7CReaderRfPCc(reader, &key->m_offset[0], D_FE_0012DBF0);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_offset[1], D_FE_0012DC00);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_offset[2], D_FE_0012DC10);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_amplitude[0], D_FE_0012DC20);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_amplitude[1], D_FE_0012DC30);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_amplitude[2], D_FE_0012DC40);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_period[0], D_FE_0012DC50);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_period[1], D_FE_0012DC60);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_period[2], D_FE_0012DC70);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_phase[0], D_FE_0012DC80);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_phase[1], D_FE_0012DC90);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_phase[2], D_FE_0012DCA0);
        break;
    }
    case 5: {
        ApeMatrixKey *key = KEY_AT(self, ApeMatrixKey, index);
        AMtx *matrix = &key->m_matrix;

        matrix->row[0].q = _9AMtxConst$IDENTITY.row[0].q;
        matrix->row[1].q = _9AMtxConst$IDENTITY.row[1].q;
        matrix->row[2].q = _9AMtxConst$IDENTITY.row[2].q;
        matrix->row[3].q = _9AMtxConst$IDENTITY.row[3].q;
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_time, D_FE_0012DB58);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[0].f[0], D_FE_0012DCB0);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[0].f[1], D_FE_0012DCC0);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[0].f[2], D_FE_0012DCD0);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[1].f[0], D_FE_0012DCE0);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[1].f[1], D_FE_0012DCF0);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[1].f[2], D_FE_0012DD00);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[2].f[0], D_FE_0012DD10);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[2].f[1], D_FE_0012DD20);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[2].f[2], D_FE_0012DD30);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[3].f[0], D_FE_0012DD40);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[3].f[1], D_FE_0012DD50);
        Read__Q23IFF7CReaderRfPCc(reader, &matrix->row[3].f[2], D_FE_0012DD60);
        break;
    }
    case 6: {
        ApeVecTime16Key *key = KEY_AT(self, ApeVecTime16Key, index);

        Read__Q23IFF7CReaderRUsPCc(reader, &key->m_time, D_FE_0012DB58);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_vec[0], D_FE_0012DB68);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_vec[1], D_FE_0012DB78);
        Read__Q23IFF7CReaderRfPCc(reader, &key->m_vec[2], D_FE_0012DB88);
        break;
    }
    case 7: {
        ApeVec16Key *key = KEY_AT(self, ApeVec16Key, index);

        Read__Q23IFF7CReaderRUsPCc(reader, &key->m_time, D_FE_0012DB58);
        Read__Q23IFF7CReaderRUsPCc(reader, &key->m_vec[0], D_FE_0012DB68);
        Read__Q23IFF7CReaderRUsPCc(reader, &key->m_vec[1], D_FE_0012DB78);
        Read__Q23IFF7CReaderRUsPCc(reader, &key->m_vec[2], D_FE_0012DB88);
        break;
    }
    case 8: {
        ApeVec8Key *key = KEY_AT(self, ApeVec8Key, index);

        Read__Q23IFF7CReaderRUcPCc(reader, &key->m_time, D_FE_0012DB58);
        Read__Q23IFF7CReaderRUcPCc(reader, &key->m_vec[0], D_FE_0012DB68);
        Read__Q23IFF7CReaderRUcPCc(reader, &key->m_vec[1], D_FE_0012DB78);
        Read__Q23IFF7CReaderRUcPCc(reader, &key->m_vec[2], D_FE_0012DB88);
        break;
    }
    }
}

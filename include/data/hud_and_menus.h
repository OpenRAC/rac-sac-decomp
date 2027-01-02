/* Heads-up display, menus and messages. */

/* Challenges of a level: text numbers and preview pictures. */
typedef struct {
    s32 level;
    s32 first_title;
    s32 last_title;
    s32 first_text;
    s32 unk_10;
    s32 *pictures;
} ChallengeLevel;

typedef struct {
    tPAUSEMENU_NODE *items[8];
    u8 gadget_bot_enabled;
    u8 vehicle_enabled;
    u8 unk_22[6];
} ChallengeMenuItems;

/* A row of the cheat screen. */
typedef struct {
    s32 text;
    s32 skill_points;
    u32 picture;
    u32 cheat;
} CheatRow;

typedef struct {
    s32 text;
    s32 level;
    u32 movie;
    s32 picture;
} CinematicInfo;

typedef struct {
    s32 skin;
    u32 icon;
    u32 text;
} SkinInfo;

typedef struct {
    SkinInfo skins[7];
    u8 unk_54[4];
} ClankSkinInfos;

typedef struct {
    u32 window;
    u32 text_widget;
    u32 button_widget;
    u32 label;
    u32 first_button;
    u32 last_button;
} DialogLayout;

typedef struct {
    u8 column;
    u8 row;
    u8 offset;
    u8 width;
} HangulJamoGlyph;

typedef struct {
    s32 two_glyphs;
    s32 three_glyphs;
} HangulVowelLayout;

/* A help hint with the arguments of the call that shows it. */
typedef struct {
    char *text;
    s32 id;
    u32 duration;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E[2];
} HelpMessage;

typedef struct {
    char *texture_path;
    u32 *icons;
    u32 first_text;
    u32 end_text;
    u32 first_value;
    u32 unk_14;
    u32 texture;
} HelpMoveList;

typedef struct {
    HelpMoveList list;
    u8 unk_1C[4];
} HelpMoveListSlot;

typedef struct {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
} HUD_BoundingBox16;

typedef struct {
    u32 state;
    u32 saved_state;
    u32 request;
    u32 next_state;
    s32 locked;
    u16 unk_14;
    u16 unk_16;
    u32 color;
    s16 offset;
    u8 unk_1E[2];
    s32 timer;
    f32 speed_in;
    f32 speed_out;
    f32 fade;
    u16 range;
    u8 unk_32[6];
} HUD_MainHudElementData;

/* Color of the kill counter from a share of the goal on. */
typedef struct {
    f32 fraction;
    u32 period;
    u32 color;
} KillCounterColor;

typedef struct {
    KillCounterColor steps[5];
    u8 unk_3C[4];
} KillCounterColors;

typedef struct {
    char *name;
    u32 level;
} LevelListEntry;

/* A lightning bolt of the level-up screen. */
typedef struct {
    f32 start_width;
    f32 end_width;
    u32 start_color;
    u32 end_color;
    f32 density;
    f32 texture_step;
} LevelUpBolt_Params;

/* Particles of the level-up burst. */
typedef struct {
    f32 lifetime;
    f32 unk_04;
    f32 sizes[3];
    u32 colors[3];
} LevelUpBurstSettings;

typedef struct {
    char *name;
    f32 map_left;
    f32 map_top;
    f32 map_right;
    f32 map_bottom;
    f32 world_left;
    f32 world_top;
    f32 world_right;
    f32 world_bottom;
    u8 scale_ready;
    u8 unk_25[3];
    f32 inverse_world_width;
    f32 inverse_world_height;
    f32 map_width;
    f32 map_height;
} MapCalibration;

typedef struct {
    MapCalibration *sections[3];
} MapCalibrationRow;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 width;
    s8 drop;
} McpFontGlyph;

typedef struct {
    s32 type;
    void *start;
    void *run;
    void *finish;
    void *fail;
} MemCardTask;

typedef struct {
    char *names[15];
} MovieNameRow;

typedef struct {
    s32 text;
    u32 widget;
    u32 box_widget;
    u8 is_string;
    u8 unk_0D[3];
    u32 icon;
    u32 icon_box_widget;
    u32 color;
    u32 selected_color;
    u32 inactive_color;
    u8 use_node_color;
    u8 unk_25[3];
    s32 justify;
    u32 icon_color;
} PauseMenuSubNode;

typedef struct {
    s32 icon;
    u32 widget;
} PlanetIcon;

typedef struct {
    f32 left;
    f32 right;
    f32 bottom;
    f32 top;
    f32 near_plane;
    f32 far_plane;
} PreviewOrtho;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
} PreviewPlacement;

typedef struct {
    u32 background;
    u32 frame;
    u32 slots;
    u32 icons;
    u32 bars;
    s32 unk_14;
    u32 name;
    u32 ammo;
} QuickSelectLayout;

typedef struct {
    f32 inner_spin;
    f32 outer_spin;
    f32 height;
    f32 width;
    u32 inner_color;
    u32 outer_color;
    u32 inner_lock_color;
    u32 outer_lock_color;
} ReticleParams;

typedef struct {
    ReticleParams settings;
    u8 unk_20[8];
} ReticleParamsSlot;

/* Size of the reticle on a kind of target. */
typedef struct {
    u32 target;
    f32 scale;
} ReticleTargetScale;

/* Color of the round counter from a share of the rounds on. */
typedef struct {
    f32 ratio;
    f32 unk_04;
    u32 color;
} RoundCounterColor;

typedef struct {
    RoundCounterColor steps[5];
    u8 unk_3C[4];
} RoundCounterColors;

typedef struct {
    u16 code;
    u16 character;
} SjisCode;

typedef struct {
    s32 flag;
    u16 text;
    u16 icon;
    u32 description;
    u16 picture;
    u8 level;
    u8 unk_0F;
} SkillPointInfo;

typedef struct {
    SkinInfo *skins;
    u32 count;
} SkinList;

typedef struct {
    tPAUSEMENU_NODE *items[6];
    u8 unk_18[8];
} SpecialMenuItems;

typedef struct {
    u32 signature;
    u32 texture;
} TextureEntry;

typedef struct {
    u32 color_from;
    u32 color_to;
    f32 value;
    f32 minimum;
    f32 maximum;
    f32 step_up;
    f32 step_down;
    u8 rising;
    u8 unk_1D[3];
    s32 mode;
    s32 timer;
} tHUDCYCLEFX;

/* Flashing of the timer below a time limit. */
typedef struct {
    f32 limit;
    f32 period;
    u32 color_odd;
    u32 color_even;
} TimerWarning;

typedef struct {
    tPAUSEMENU_NODE **items;
    u32 count;
    s32 selection;
    f32 text_scale;
    f32 selected_text_scale;
    u32 flags;
    u32 widget_color;
    u32 cursor_color;
    u32 selected_color;
    u8 unk_24[36];
    s32 item_height;
    u8 unk_4C[4];
    s32 limit_top;
    s32 limit_bottom;
    s32 limit_left;
    s32 limit_right;
    u8 unk_60[20];
    u32 items_per_page;
    u32 separator_color;
    u32 selected_separator_color;
    u8 unk_80[8];
    s32 inner_top;
    s32 inner_bottom;
    s32 inner_left;
    s32 inner_right;
    s32 scroll_bar_mode;
    u8 scroll_bar_overlaps;
    u8 unk_9D[3];
    s32 scroll_bar_border;
} tPAUSEMENU;

typedef struct {
    PauseMenuSubNode nodes[4];
    f32 scale_x;
    f32 scale_y;
    u32 widget;
    u8 active;
    u8 visible;
    u8 unk_CE[2];
    u32 screen;
    u8 unk_D4[12];
    u8 use_hack_color;
    u8 unk_E1[3];
} tPAUSEMENU_NODE;

typedef struct {
    tPAUSEMENU_NODE item;
    u8 unk_E4[4];
} tPAUSEMENU_NODESlot;

typedef struct {
    tPAUSEMENU menu;
    u8 unk_A4[4];
} tPAUSEMENUSlot;

typedef struct {
    u32 hash;
    void *texture;
} TxtIndex;

typedef struct {
    u32 id;
    f32 unk_04[6];
    s32 unk_1C;
} VendorItemInfo;

/* Place and size of a weapon on the level-up screen. */
typedef struct {
    f32 x;
    f32 y;
    f32 scale;
    f32 height;
    u8 turned;
    u8 unk_11[3];
} WeaponLevelUpPose;

typedef struct {
    void *next;
    s32 name;
    s32 icon;
    u32 gadget;
} WrenchPowerEntry;

/*
** EPITECH PROJECT, 2026
** Structure .h
** File description:
** Stock all the structure for our project
*/

#ifndef STRCT
    #define STRCT
    #include "my.h"

// Struct managing the startup window
typedef struct boot_s {
    sfTexture *bgtexture;
    sfSprite *bgsprite;
    sfSound *bootsound;
    sfSoundBuffer *soundbuffer;
    sfIntRect rect;
    sfClock *clock;
    int frame;
} boot_t;

// Struct managing the panel of the UI
typedef struct panel_s {
    sfTexture *paneltexture;
    sfSprite *panelsprite;
} panel_t;

// Struct managing the rotation and size of the Map
typedef struct map_s {
    int width;
    int height;
    float angle_x;
    float angle_y;
    float scale;
    float offset_x;
    float offset_y;
    int **init_map;
    sfVector3f **dd_map;
    sfCircleShape *sel;
    sfVector2f *sel_som;
    sfVector2i intpos;
    sfTexture *dirt;
    sfTexture *floor;
    sfTexture *rock;
    sfRenderStates vert_ary;

} map_t;

// Struct managing the rise button
typedef struct rise_s {
    sfTexture *risetexture;
    sfSprite *risesprite;
    sfIntRect rect;
    sfVector2f pos;
    sfFloatRect bounds;
    bool pressed;
} rise_t;

// Struct managing the lower button
typedef struct lower_s {
    sfTexture *lowertexture;
    sfSprite *lowersprite;
    sfIntRect rect;
    sfVector2f pos;
    sfFloatRect bounds;
    bool pressed;
} lower_t;

// Struct managing the flatten button
typedef struct flatten_s {
    sfTexture *flattentexture;
    sfSprite *flattensprite;
    sfIntRect rect;
    sfVector2f pos;
    sfFloatRect bounds;
    bool pressed;
} flatten_t;

// Struct managing the file button
typedef struct filebtn_s {
    sfTexture *filetexture;
    sfSprite *filesprite;
    sfIntRect rect;
    sfVector2f pos;
    sfFloatRect bounds;
    bool pressed;
} filebtn_t;

// Struct to manage all buttons struct
typedef struct buttons_s {
    rise_t *risebtn;
    lower_t *lowerbtn;
    flatten_t *flattenbtn;
    filebtn_t *filebtn;
    map_t *map;
} button_t;
#endif

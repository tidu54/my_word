/*
** EPITECH PROJECT, 2026
** Init button
** File description:
** Initalize the button for the project
*/

#include "../../include/my.h"

filebtn_t *load_filebtn(void)
{
    filebtn_t *files = malloc(sizeof(filebtn_t));
    char *filetxtr = "assets/UI/filebtn.png";
    sfVector2f size = {0.18, 0.18};

    if (!files)
        return NULL;
    files->pos = (sfVector2f){10, -5};
    files->filetexture = sfTexture_createFromFile(filetxtr, NULL);
    files->filesprite = sfSprite_create();
    if (!files->filetexture || !files->filesprite)
        return NULL;
    sfSprite_setTexture(files->filesprite, files->filetexture, sfTrue);
    files->rect = (sfIntRect){0, 0, 512, 459};
    sfSprite_setTextureRect(files->filesprite, files->rect);
    sfSprite_setScale(files->filesprite, size);
    sfSprite_setPosition(files->filesprite, files->pos);
    files->bounds = sfSprite_getGlobalBounds(files->filesprite);
    files->pressed = false;
    return files;
}

rise_t *load_risebtn(void)
{
    rise_t *rise = malloc(sizeof(rise_t));
    char *lowertxtr = "assets/UI/upper.png";
    sfVector2f size = {0.7, 0.7};

    if (!rise)
        return NULL;
    rise->pos = (sfVector2f){32, 250};
    rise->risetexture = sfTexture_createFromFile(lowertxtr, NULL);
    rise->risesprite = sfSprite_create();
    if (!rise->risetexture || !rise->risesprite)
        return NULL;
    rise->rect = (sfIntRect){0, 0, 256, 256};
    sfSprite_setTexture(rise->risesprite, rise->risetexture, sfTrue);
    sfSprite_setTextureRect(rise->risesprite, rise->rect);
    sfSprite_setScale(rise->risesprite, size);
    sfSprite_setPosition(rise->risesprite, rise->pos);
    rise->bounds = sfSprite_getGlobalBounds(rise->risesprite);
    rise->pressed = false;
    return rise;
}

lower_t *load_lowerbtn(void)
{
    lower_t *lower = malloc(sizeof(lower_t));
    char *lowertxtr = "assets/UI/lower.png";
    sfVector2f size = {0.7, 0.7};

    if (!lower)
        return NULL;
    lower->pos = (sfVector2f){32, 410};
    lower->lowertexture = sfTexture_createFromFile(lowertxtr, NULL);
    lower->lowersprite = sfSprite_create();
    if (!lower->lowertexture || !lower->lowersprite)
        return NULL;
    lower->rect = (sfIntRect){0, 0, 256, 256};
    sfSprite_setTexture(lower->lowersprite, lower->lowertexture, sfTrue);
    sfSprite_setTextureRect(lower->lowersprite, lower->rect);
    sfSprite_setScale(lower->lowersprite, size);
    sfSprite_setPosition(lower->lowersprite, lower->pos);
    lower->bounds = sfSprite_getGlobalBounds(lower->lowersprite);
    lower->pressed = false;
    return lower;
}

flatten_t *load_flattenbtn(void)
{
    flatten_t *flat = malloc(sizeof(flatten_t));
    char *flattxtr = "assets/UI/flat.png";
    sfVector2f size = {0.7, 0.7};

    if (!flat)
        return NULL;
    flat->pos = (sfVector2f){32, 70};
    flat->flattentexture = sfTexture_createFromFile(flattxtr, NULL);
    flat->flattensprite = sfSprite_create();
    flat->rect = (sfIntRect){0, 0, 256, 256};
    if (!flat->flattentexture || !flat->flattensprite)
        return NULL;
    sfSprite_setTexture(flat->flattensprite, flat->flattentexture, sfTrue);
    sfSprite_setTextureRect(flat->flattensprite, flat->rect);
    sfSprite_setScale(flat->flattensprite, size);
    sfSprite_setPosition(flat->flattensprite, flat->pos);
    flat->bounds = sfSprite_getGlobalBounds(flat->flattensprite);
    flat->pressed = false;
    return flat;
}

button_t *load_button(map_t *map)
{
    button_t *buttons = malloc(sizeof(button_t));

    if (!buttons)
        return NULL;
    buttons->map = map;
    buttons->filebtn = load_filebtn();
    buttons->flattenbtn = load_flattenbtn();
    buttons->lowerbtn = load_lowerbtn();
    buttons->risebtn = load_risebtn();
    if (!buttons->filebtn || !buttons->flattenbtn || !buttons->lowerbtn
        || !buttons->risebtn)
        return NULL;
    return buttons;
}

/*
** EPITECH PROJECT, 2026
** Buttons
** File description:
** Manage the differents button of the project
*/

#include "../../include/my.h"

static bool rise_clicked(sfVector2i *mouse, rise_t *rise)
{
    if (mouse->x < rise->pos.x || mouse->x > rise->pos.x + (256 * 0.7))
        return false;
    if (mouse->y < rise->pos.y || mouse->y > rise->pos.y + (256 * 0.7))
        return false;
    return true;
}

static bool lower_clicked(sfVector2i *mouse, lower_t *lower)
{
    if (mouse->x < lower->pos.x || mouse->x > lower->pos.x + (256 * 0.7))
        return false;
    if (mouse->y < lower->pos.y || mouse->y > lower->pos.y + (256 * 0.7))
        return false;
    return true;
}

static bool flat_clicked(sfVector2i *mouse, flatten_t *flat)
{
    if (mouse->x < flat->pos.x || mouse->x > flat->pos.x + (256 * 0.7))
        return false;
    if (mouse->y < flat->pos.y || mouse->y > flat->pos.y + (256 * 0.7))
        return false;
    return true;
}

void rise_use(button_t *button)
{
    int x = button->map->intpos.x;
    int y = button->map->intpos.y;

    button->risebtn->rect.left += 256;
    sfSprite_setTextureRect(button->risebtn->risesprite,
        button->risebtn->rect);
    button->map->init_map[x][y]++;
    button->risebtn->pressed = true;
}

void lower_use(button_t *button)
{
    int x = button->map->intpos.x;
    int y = button->map->intpos.y;

    button->lowerbtn->rect.left += 256;
    sfSprite_setTextureRect(button->lowerbtn->lowersprite,
        button->lowerbtn->rect);
    button->map->init_map[x][y]--;
    button->lowerbtn->pressed = true;
}

void flat_use(button_t *button)
{
    int x = button->map->intpos.x;
    int y = button->map->intpos.y;

    button->flattenbtn->rect.left += 256;
    sfSprite_setTextureRect(button->flattenbtn->flattensprite,
        button->flattenbtn->rect);
    button->map->init_map[x][y] = 0;
    button->flattenbtn->pressed = true;
}

button_t *was_clicked(button_t *button)
{
    if (button->risebtn->pressed == true) {
        button->risebtn->pressed = false;
        button->risebtn->rect.left -= 256;
        sfSprite_setTextureRect(button->risebtn->risesprite,
            button->risebtn->rect);
    }
    if (button->lowerbtn->pressed == true) {
        button->lowerbtn->pressed = false;
        button->lowerbtn->rect.left -= 256;
        sfSprite_setTextureRect(button->lowerbtn->lowersprite,
            button->lowerbtn->rect);
    }
    if (button->flattenbtn->pressed == true) {
        button->flattenbtn->pressed = false;
        button->flattenbtn->rect.left -= 256;
        sfSprite_setTextureRect(button->flattenbtn->flattensprite,
            button->flattenbtn->rect);
    }
    return button;
}

void button(button_t *button, sfRenderWindow *window, sfEvent *event)
{
    sfVector2i mouse = sfMouse_getPositionRenderWindow(window);

    button = was_clicked(button);
    if (event->type == sfEvtMouseButtonPressed) {
        if (rise_clicked(&mouse, button->risebtn))
            rise_use(button);
        if (lower_clicked(&mouse, button->lowerbtn))
            lower_use(button);
        if (flat_clicked(&mouse, button->flattenbtn))
            flat_use(button);
    }
}

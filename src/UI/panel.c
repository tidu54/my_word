/*
** EPITECH PROJECT, 2026
** Panel
** File description:
** Manage the panel UI of the project
*/

#include "../../include/my.h"

static void destroy_button_assets(button_t *button)
{
    if (button->filebtn) {
        if (button->filebtn->filesprite)
            sfSprite_destroy(button->filebtn->filesprite);
        if (button->filebtn->filetexture)
            sfTexture_destroy(button->filebtn->filetexture);
    }
    free(button->filebtn);
}

static void destroy_button_bis(button_t *button)
{
    if (button->risebtn) {
        if (button->risebtn->risesprite)
            sfSprite_destroy(button->risebtn->risesprite);
        if (button->risebtn->risetexture)
            sfTexture_destroy(button->risebtn->risetexture);
    }
    free(button->risebtn);
    if (button->lowerbtn) {
        if (button->lowerbtn->lowersprite)
            sfSprite_destroy(button->lowerbtn->lowersprite);
        if (button->lowerbtn->lowertexture)
            sfTexture_destroy(button->lowerbtn->lowertexture);
    }
    free(button->lowerbtn);
    destroy_button_assets(button);
}

static void destroy_button(button_t *button)
{
    if (button->flattenbtn) {
        if (button->flattenbtn->flattensprite)
            sfSprite_destroy(button->flattenbtn->flattensprite);
        if (button->flattenbtn->flattentexture)
            sfTexture_destroy(button->flattenbtn->flattentexture);
    }
    free(button->flattenbtn);
    destroy_button_bis(button);
}

static void destroy_assets(panel_t *panel, button_t *button)
{
    if (panel->panelsprite)
        sfSprite_destroy(panel->panelsprite);
    if (panel->paneltexture)
        sfTexture_destroy(panel->paneltexture);
    if (button)
        destroy_button(button);
    free(button);
    free(panel);
}

panel_t *load_background(void)
{
    panel_t *panel = malloc(sizeof(panel_t));
    char *uipanel = "assets/UI/worldui.png";
    sfVector2f size = {4.8, 3.5};

    if (!panel)
        return NULL;
    panel->paneltexture = sfTexture_createFromFile(uipanel, NULL);
    panel->panelsprite = sfSprite_create();
    sfSprite_setTexture(panel->panelsprite, panel->paneltexture, sfTrue);
    sfSprite_setScale(panel->panelsprite, size);
    return panel;
}

bool draw_ui(map_t *map, sfRenderWindow *window, sfEvent *event)
{
    panel_t *panel = load_background();
    button_t *buttons = load_button(map);

    if (!buttons || !panel)
        return false;
    sfRenderWindow_drawSprite(window, panel->panelsprite, NULL);
    button(buttons, window, event);
    sfRenderWindow_drawSprite(window, buttons->filebtn->filesprite, NULL);
    sfRenderWindow_drawSprite(window, buttons->lowerbtn->lowersprite, NULL);
    sfRenderWindow_drawSprite(window, buttons->flattenbtn->flattensprite, NULL);
    sfRenderWindow_drawSprite(window, buttons->risebtn->risesprite, NULL);
    destroy_assets(panel, buttons);
    return true;
}

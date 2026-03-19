/*
** EPITECH PROJECT, 2026
** Boot menu
** File description:
** Manage the boot menu of our project
*/

#include "../../include/my.h"
#include "../../include/assets.h"

static void destroy_assets(boot_t *boot, sfRenderWindow *window)
{
    if (boot->bgsprite)
        sfSprite_destroy(boot->bgsprite);
    if (boot->bgtexture)
        sfTexture_destroy(boot->bgtexture);
    if (boot->clock)
        sfClock_destroy(boot->clock);
    if (boot->bootsound)
        sfSound_destroy(boot->bootsound);
    if (boot->soundbuffer)
        sfSoundBuffer_destroy(boot->soundbuffer);
    free(boot);
    if (window)
        sfRenderWindow_destroy(window);
}

boot_t *struct_init(void)
{
    boot_t *boot = malloc(sizeof(boot_t));

    if (!boot)
        return NULL;
    boot->soundbuffer = sfSoundBuffer_createFromFile(bootaudio);
    boot->bgtexture = sfTexture_createFromFile(bgboot, NULL);
    boot->bgsprite = sfSprite_create();
    if (!boot->bgtexture || !boot->bgsprite)
        return NULL;
    sfSprite_setTexture(boot->bgsprite, boot->bgtexture, sfTrue);
    boot->rect.height = 450;
    boot->rect.left = 0;
    boot->rect.top = 0;
    boot->rect.width = 800;
    boot->frame = 0;
    sfSprite_setTextureRect(boot->bgsprite, boot->rect);
    boot->clock = sfClock_create();
    boot->bootsound = sfSound_create();
    sfSound_setBuffer(boot->bootsound, boot->soundbuffer);
    return boot;
}

//spritesheet is 800x450
void anim_boot_sprite(boot_t *boot)
{
    sfTime timing = sfClock_getElapsedTime(boot->clock);
    float delta_time = sfTime_asSeconds(timing);

    if (delta_time > 0.05f) {
        boot->rect.left += 800;
        if (boot->rect.left >= 8000) {
            boot->rect.top += 450;
            boot->rect.left = 0;
        }
        sfSprite_setTextureRect(boot->bgsprite, boot->rect);
        boot->frame += 1;
        sfClock_restart(boot->clock);
        if (boot->rect.top == 2700)
            return;
    }
}

void draw_boot(sfRenderWindow *window, boot_t *boot)
{
    sfRenderWindow_clear(window, sfWhite);
    sfRenderWindow_drawSprite(window, boot->bgsprite, NULL);
    sfRenderWindow_display(window);
}

static void check_event(sfEvent event, sfRenderWindow *win)
{
    if (event.type == sfEvtClosed)
        sfRenderWindow_close(win);
}

int bootproject(boot_t *boot)
{
    sfVideoMode mode = {800, 450, 32};
    sfRenderWindow *window;
    sfEvent event;

    boot = struct_init();
    if (!boot)
        return 84;
    window = sfRenderWindow_create(mode, "Loading...", sfDefaultStyle, NULL);
    sfSound_play(boot->bootsound);
    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            check_event(event, window);
        anim_boot_sprite(boot);
        draw_boot(window, boot);
        if (boot->frame == 51) {
            break;
        }
    }
    destroy_assets(boot, window);
    return 0;
}

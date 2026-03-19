/*
** EPITECH PROJECT, 2026
** My World
** File description:
** Our own terraformer program
*/

#include "../include/my.h"

static sfRenderWindow *win_crt(char *name)
{
    sfRenderWindow *win;

    win = sfRenderWindow_create((sfVideoMode){1920, 1080, 32}, name,
        sfClose, NULL);
    return win;
}

static void check_event(sfEvent event, sfRenderWindow *win, map_t *m_inf)
{
    sfVector2i pos_s;

    if (event.type == sfEvtClosed)
        sfRenderWindow_close(win);
    if (event.type == sfEvtMouseButtonPressed) {
        pos_s = sfMouse_getPositionRenderWindow(win);
        select_point(m_inf, &pos_s);
    }
    if (event.type == sfEvtKeyPressed) {
        up_down_cam(event, m_inf);
        movcam(event, m_inf);
    }
}

int **gen_int_map(map_t *m_inf)
{
    int **map = malloc(m_inf->height * sizeof(int *));

    if (!map)
        return NULL;
    for (int i = 0; i < m_inf->height; i++) {
        map[i] = malloc(m_inf->width * sizeof(int));
        if (!map[i])
            return NULL;
    }
    for (int i = 0; i < m_inf->height; i++)
        for (int j = 0; j < m_inf->width; j++)
            map[i][j] = 0;
    return map;
}

bool runtime(sfRenderWindow *w, map_t *m_inf)
{
    sfEvent event;

    m_inf->init_map = gen_int_map(m_inf);
    m_inf->dd_map = create_2d_map(m_inf->init_map, m_inf);
    while (sfRenderWindow_isOpen(w)) {
        m_inf->dd_map = update_2d_map(m_inf, m_inf->dd_map, m_inf->init_map);
        sfRenderWindow_clear(w, sfBlack);
        while (sfRenderWindow_pollEvent(w, &event))
            check_event(event, w, m_inf);
        if (draw_2d_map(w, m_inf->dd_map, m_inf) == false ||
            draw_ui(m_inf, w, &event) == false)
            return false;
        if (m_inf->sel != NULL) {
            sfCircleShape_setPosition(m_inf->sel, *m_inf->sel_som);
            sfRenderWindow_drawCircleShape(w, m_inf->sel, NULL);
        }
        sfRenderWindow_display(w);
    }
    freemap(m_inf->dd_map, m_inf->width);
    return true;
}

bool initmap_s(map_t *map_inf)
{
    map_inf->width = 20;
    map_inf->height = 20;
    map_inf->angle_x = DEG_TO_RAD(45.0);
    map_inf->angle_y = DEG_TO_RAD(35.264);
    map_inf->scale = 50.0f;
    map_inf->offset_x = 1100.0f;
    map_inf->offset_y = 400.0f;
    map_inf->dd_map = NULL;
    map_inf->sel = NULL;
    map_inf->vert_ary = sfRenderStates_default();
    map_inf->intpos.x = 0;
    map_inf->intpos.y = 0;
    map_inf->floor = sfTexture_createFromFile("assets/floor.png", NULL);
    map_inf->rock = sfTexture_createFromFile("assets/rock.png", NULL);
    map_inf->dirt = sfTexture_createFromFile("assets/dirt.png", NULL);
    if (!map_inf->floor || !map_inf->rock || !map_inf->dirt)
        return false;
    return true;
}

static void allfree(map_t *map_inf, sfRenderWindow *win)
{
    sfRenderWindow_destroy(win);
    sfTexture_destroy(map_inf->dirt);
    sfTexture_destroy(map_inf->rock);
    sfTexture_destroy(map_inf->floor);
    free(map_inf);
}

static bool init(map_t *map_inf, boot_t *boot)
{
    if (initmap_s(map_inf) == false) {
        fprintf(stderr, "Error : asset not found");
        return false;
    }
    if (bootproject(boot) == 84)
        return false;
    return true;
}

int main(int ac, char **av)
{
    map_t *map_inf = malloc(sizeof(map_t));
    sfRenderWindow *win;
    boot_t *boot = NULL;

    if (!map_inf)
        return 84;
    if (ac >= 2 && av[1][0] == '-' && av[1][1] == 'h') {
        printf("Selectioner un pont, et a l'aide des bouton,"
            "montez ou baisser ce point");
        return 0;
    }
    if (init(map_inf, boot) == false)
        return 84;
    win = win_crt("my_world");
    if (runtime(win, map_inf) == false || !win) {
        fprintf(stderr, "Error : Memory issue");
        return 84;
    }
    allfree(map_inf, win);
    return 0;
}

/*
** EPITECH PROJECT, 2026
** My World
** File description:
** Our own terraformer program
*/

#include "../include/my.h"

void movcam(sfEvent event, map_t *m_inf)
{
    if (event.key.code == sfKeyZ)
        m_inf->offset_y -= 5;
    if (event.key.code == sfKeyS)
        m_inf->offset_y += 5;
    if (event.key.code == sfKeyQ)
        m_inf->offset_x -= 5;
    if (event.key.code == sfKeyD)
        m_inf->offset_x += 5;
    if (event.key.code == sfKeyC)
        m_inf->scale += 5;
    if (event.key.code == sfKeyF && (m_inf->scale > 6))
        m_inf->scale -= 5;
}

void up_down_cam(sfEvent event, map_t *m_inf)
{
    if (event.key.code == sfKeyUp && (m_inf->angle_x < 0.785398 ||
            m_inf->angle_y < 0.615473)) {
        m_inf->angle_x += 0.04;
        m_inf->angle_y += 0.04;
    }
    if (event.key.code == sfKeyDown && (m_inf->angle_x > 0.225398 ||
            m_inf->angle_y > 0.055473)) {
        m_inf->angle_x -= 0.04;
        m_inf->angle_y -= 0.04;
    }
}

static void destroy_sel(map_t *m_inf)
{
    if (m_inf->sel != NULL) {
        sfCircleShape_destroy(m_inf->sel);
        m_inf->sel = NULL;
    }
}

static void set_cercle(sfCircleShape *cr, sfVector2f *f_map)
{
    sfCircleShape_setFillColor(cr, sfRed);
    sfCircleShape_setRadius(cr, 5);
    sfCircleShape_setPosition(cr, *f_map);
}

static bool set_point(map_t *m_inf, sfVector2i *pos_s, int x, int y)
{
    sfVector2f pos_sf;
    sfCircleShape *cr = NULL;
    sfVector2f f_map = {.x = m_inf->dd_map[x][y].x, .y =
            m_inf->dd_map[x][y].y};

    pos_sf.x = (float)pos_s->x;
    pos_sf.y = (float)pos_s->y;
    if (pos_sf.x + 10 > m_inf->dd_map[x][y].x && m_inf->dd_map[x][y].x >
        pos_sf.x - 10 && pos_sf.y + 10 > m_inf->dd_map[x][y].y &&
        m_inf->dd_map[x][y].y > pos_sf.y - 10) {
        destroy_sel(m_inf);
        cr = sfCircleShape_create();
        set_cercle(cr, &f_map);
        m_inf->sel = cr;
        m_inf->sel_som = &m_inf->dd_map[x][y];
        m_inf->intpos.x = x;
        m_inf->intpos.y = y;
        return true;
    }
    return false;
}

void select_point(map_t *m_inf, sfVector2i *pos_s)
{
    int found = 0;

    for (int x = 0; x < m_inf->height; x++) {
        for (int y = 0; y < m_inf->width - 1; y++) {
            found += set_point(m_inf, pos_s, x, y) ?
                1 : 0;
        }
    }
    if (found != 1) {
        destroy_sel(m_inf);
    }
}

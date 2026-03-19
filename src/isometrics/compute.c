/*
** EPITECH PROJECT, 2026
** My compute
** File description:
** Our own terraformer program
*/

#include "../../include/my.h"

static sfVector3f project_iso_point(int x, int y, int z, map_t *m_inf)
{
    sfVector3f point;

    point.x = (x - y) * cosf(m_inf->angle_x) * m_inf->scale + m_inf->offset_x;
    point.y = (x + y) * sinf(m_inf->angle_y) * m_inf->scale - z *
        m_inf->scale + m_inf->offset_y;
    point.z = z;
    return point;
}

sfVector3f **update_2d_map(map_t *m_inf, sfVector3f **dd_map, int **td_map)
{
    if (!dd_map)
        return NULL;
    for (int x = 0; x < m_inf->height; x++)
        for (int y = 0; y < m_inf->width; y++)
            dd_map[x][y] = project_iso_point(x, y, td_map[x][y], m_inf);
    return dd_map;
}

sfVector3f **create_2d_map(int **td_map, map_t *m_inf)
{
    sfVector3f **dd_map = malloc(m_inf->height * sizeof(sfVector3f *));

    if (!dd_map)
        return NULL;
    for (int x = 0; x < m_inf->height; x++) {
        dd_map[x] = malloc(m_inf->width * sizeof(sfVector3f));
        if (!dd_map[x])
            return NULL;
    }
    dd_map = update_2d_map(m_inf, dd_map, td_map);
    return dd_map;
}

void freemap(sfVector3f **map, int map_x)
{
    for (int x = 0; x < map_x; x++)
        free(map[x]);
    free(map);
}

static sfVertexArray *create_quad(int x, int y, sfVector3f **dd_map,
    sfPrimitiveType tpy)
{
    sfVector2f uno = {.x = dd_map[x][y].x, .y = dd_map[x][y].y};
    sfVector2f dos = {.x = dd_map[x][y + 1].x, .y = dd_map[x][y + 1].y};
    sfVector2f tr = {.x = dd_map[x + 1][y + 1].x, .y = dd_map[x + 1][y + 1].y};
    sfVector2f quatro = {.x = dd_map[x + 1][y].x, .y = dd_map[x + 1][y].y};
    sfVertexArray *vertex_array = sfVertexArray_create();
    sfVertex vertex1 = {.position = uno, .color = sfWhite,
        .texCoords = (sfVector2f){0, 0}};
    sfVertex vertex2 = {.position = dos, .color = sfWhite,
        .texCoords = (sfVector2f){65, 0}};
    sfVertex vertex3 = {.position = tr, .color = sfWhite, .texCoords =
            (sfVector2f){65, 65}};
    sfVertex vertex4 = {.position = quatro, .color = sfWhite, .texCoords =
            (sfVector2f){0, 65}};

    sfVertexArray_append(vertex_array, vertex1);
    sfVertexArray_append(vertex_array, vertex2);
    sfVertexArray_append(vertex_array, vertex3);
    sfVertexArray_append(vertex_array, vertex4);
    sfVertexArray_setPrimitiveType(vertex_array, tpy);
    return (vertex_array);
}

static void setgoodtex(float z, map_t *m_inf)
{
    if (z > 7) {
        m_inf->vert_ary.texture = m_inf->rock;
        return;
    }
    if (z < 0) {
        m_inf->vert_ary.texture = m_inf->dirt;
        return;
    }
    m_inf->vert_ary.texture = m_inf->floor;
}

sfVertexArray *create_line(int x, int y, sfVector3f **dd_map,
    sfPrimitiveType tpy)
{
    sfVertexArray *vertex_array = sfVertexArray_create();
    sfVector2f uno = {.x = dd_map[x][y].x, .y = dd_map[x][y].y};
    sfVector2f dos = {.x = dd_map[x][y + 1].x, .y = dd_map[x][y + 1].y};
    sfVertex vertex1 = {.position = uno, .color = sfWhite};
    sfVertex vertex2 = {.position = dos, .color = sfWhite};

    sfVertexArray_append(vertex_array, vertex1);
    sfVertexArray_append(vertex_array, vertex2);
    sfVertexArray_setPrimitiveType(vertex_array, tpy);
    return (vertex_array);
}

static int draw_2d_vert(sfRenderWindow *window, sfVector3f **dd_map,
    map_t *m_inf)
{
    sfVertexArray *line = NULL;

    for (int x = 0; x < m_inf->height; x++) {
        for (int y = 0; y < m_inf->width - 1; y++) {
            line = create_line(x, y, dd_map, sfLines);
            sfRenderWindow_drawVertexArray(window, line, NULL);
            sfVertexArray_destroy(line);
        }
    }
    return 0;
}

bool draw_2d_map(sfRenderWindow *window, sfVector3f **dd_map, map_t *m_inf)
{
    sfVertexArray *line = NULL;

    if (!dd_map)
        return false;
    for (int x = 0; x < m_inf->height - 1; x++) {
        for (int y = 0; y < m_inf->width - 1; y++) {
            line = create_quad(x, y, dd_map, sfQuads);
            setgoodtex(dd_map[x][y].z, m_inf);
            sfRenderWindow_drawVertexArray(window, line, &m_inf->vert_ary);
            sfVertexArray_destroy(line);
        }
    }
    draw_2d_vert(window, dd_map, m_inf);
    return true;
}

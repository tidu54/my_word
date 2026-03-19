/*
** EPITECH PROJECT, 2026
** My World
** File description:
** Our own terraformer program
*/

#include "../include/my.h"

void gen_n_map(char *raw_input, map_t *m_inf)
{
    int x = atoi(raw_input);
    char *y_input = strstr(raw_input, ",");
    int y = 2;

    y_input++;
    y = atoi(y_input);
    if (x < 4)
        x = 4;
    if (y < 4)
        y = 4;
    freemap(m_inf->dd_map, m_inf->width);
    free(m_inf->init_map);
    m_inf->height = y;
    m_inf->width = x;
    m_inf->init_map = gen_int_map(m_inf);
    m_inf->dd_map = create_2d_map(m_inf->init_map, m_inf);
}

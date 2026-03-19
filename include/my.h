/*
** EPITECH PROJECT, 2026
** my.h
** File description:
** The .h that is mine
*/

#ifndef MYHI
    #define MYHI
    #define _USE_MATH_DEFINES
    #include "../lib/my.h"
    #include <math.h>
    #include <stddef.h>
    #include <unistd.h>
    #include <SFML/Graphics/RenderWindow.h>
    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #include <SFML/Audio/SoundStatus.h>
    #include <SFML/Audio/Export.h>
    #include <SFML/Audio.h>
    #include <SFML/Audio/Types.h>
    #include "struct.h"
    #define DEG_TO_RAD(angle) ((angle) * M_PI / 180.0)
int bootproject(boot_t *boot);
bool draw_ui(map_t *map, sfRenderWindow *window, sfEvent *event);
void button(button_t *button, sfRenderWindow *window, sfEvent *event);
void file_handle(filebtn_t *file, sfRenderWindow *window);
bool draw_2d_map(sfRenderWindow *window, sfVector3f **dd_map, map_t *m_inf);
button_t *load_button(map_t *map);
sfVector3f **create_2d_map(int **td_map, map_t *m_inf);
void freemap(sfVector3f **map, int map_x);
void movcam(sfEvent event, map_t *m_inf);
int **gen_int_map(map_t *m_inf);
void select_point(map_t *m_inf, sfVector2i *pos_s);
void up_down_cam(sfEvent event, map_t *m_inf);
void gen_n_map(char *raw_input, map_t *m_inf);
sfVector3f **update_2d_map(map_t *m_inf, sfVector3f **dd_map, int **td_map);
#endif

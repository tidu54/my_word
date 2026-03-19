/*
** EPITECH PROJECT, 2025
** String concate
** File description:
** Concate two strings together
*/

#include "my.h"

char *mstrcat(const char *s1, const char *s2)
{
    char *result;
    int i = 0;
    int j = 0;
    int len1;
    int len2;

    if (!s1 && !s2)
        return NULL;
    len1 = strlen(s1);
    len2 = strlen(s2);
    result = malloc(sizeof(char) * ((len1 + len2) + 1));
    if (!result)
        return NULL;
    for (; i < len1; i++)
        result[i] = s1[i];
    for (; j < len2; j++)
        result[i + j] = s2[j];
    result[i + j] = '\0';
    return result;
}

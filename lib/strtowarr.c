/*
** EPITECH PROJECT, 2025
** String to array of words
** File description:
** Split a given string into an array of words
*/

#include "my.h"

bool is_spes(char c, char const *seps)
{
    for (int i = 0; seps[i]; i++) {
        if (c == seps[i])
            return true;
    }
    return false;
}

int wordcount(char const *str, char const *seps)
{
    int words = 0;
    bool in_word = false;

    if (!str || !seps)
        return -1;
    for (int i = 0; str[i]; i++) {
        if (!is_spes(str[i], seps) && !in_word) {
            words++;
            in_word = true;
        }
        if (is_spes(str[i], seps)) {
            in_word = false;
        }
    }
    return words;
}

char *buffer_alloc(int i, int bufindex, char const *str)
{
    char *buffer = malloc(sizeof(char) * (bufindex + 1));
    int a = i - bufindex;
    int y = 0;

    if (!buffer)
        return NULL;
    for (; y < bufindex; y++)
        buffer[y] = str[a + y];
    buffer[bufindex] = '\0';
    return buffer;
}

char **strtowarr(char const *str, char const *seps)
{
    int words = wordcount(str, seps) + 1;
    char **array = malloc(sizeof(char *) * (words));
    int bufindex = 0;
    int index = 0;

    if (!str || !seps || !array)
        return NULL;
    for (words = 0; str[words]; words++) {
        bufindex += !is_spes(str[words], seps) ? 1 : 0;
        if (is_spes(str[words], seps) && bufindex != 0) {
            array[index] = buffer_alloc(words, bufindex, str);
            index++;
            bufindex = 0;
        }
    }
    array[index] = bufindex != 0 ? buffer_alloc(words, bufindex, str): NULL;
    if (bufindex != 0)
        index++;
    array[index] = NULL;
    return array;
}

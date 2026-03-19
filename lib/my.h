/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** the .h that is mine
*/

#ifndef MYH
    #define MYH
    #define _GNU_SOURCE
    #include <stdlib.h>
    #include <sys/types.h>
    #include <sys/stat.h>
    #include <sys/time.h>
    #include <sys/wait.h>
    #include <sys/resource.h>
    #include <dirent.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <string.h>
    #include <signal.h>
    #include <stdio.h>
    #include <stdarg.h>
    #include <stdbool.h>
void mputchar(char c);
void mputstr(char const *str);
int mstrlen(char const *str);
char *mstrcpy(char *dest, char *src);
int mstrcmp(char const *s1, char const *s2);
int mstrncmp(char const *s1, char const *s2, int n);
char *mstrdup(char const *src);
int mpnbr_base(int nbr, char const *base, char sign);
int mprintf(const char *format, ...);
char *mstrcat(const char *s1, const char *s2);
char **strtowarr(char const *str, char const *seps);
int mstrchr(char *str, char c);
#endif

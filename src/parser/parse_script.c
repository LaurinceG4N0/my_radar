/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools to parse script
*/

#include "my_radar.h"

static int read_script(FILE *script_file, script_data_t **datas)
{
    char *line = NULL;
    size_t len = 0;
    int len_line = 0;
    int result = SUCCESS;

    while (result == SUCCESS && getline(&line, &len, script_file) != -1) {
        len_line = my_strlen(line);
        if (len_line > 0 && line[len_line - 1] == '\n')
            line[len_line - 1] = '\0';
        if (add_script_data(datas, line))
            result = ERROR_PARSE_DATA;
    }
    free(line);
    return result;
}

int parse_script(const char *script_name, script_data_t **datas)
{
    FILE *script_file = fopen(script_name, "r");
    int result = SUCCESS;

    if (!script_file)
        return (ERROR_FILE_OPEN);
    result = read_script(script_file, datas);
    fclose(script_file);
    if (!*datas)
        result = ERROR_PARSE_DATA;
    return (result);
}

static void display_numbers(script_row_t *row)
{
    for (int i = 0; i < row->count; i++) {
        my_printf("%d", row->numbers[i]);
        if (i < row->count - 1)
            my_printf(" | ");
    }
}

void display_script(script_data_t *datas)
{
    script_data_t *curr = datas;

    if (curr == NULL) {
        my_printf("\n[INFO] La liste de scripts est vide.\n");
        return;
    }
    my_printf("\n======== DÉBUT AFFICHAGE DES SCRIPTS ========\n");
    while (curr != NULL) {
        my_printf("\n[Ligne de Script] Lettre: %c\n", curr->row->letter);
        my_printf("  -> Nombre d'éléments: %d\n", curr->row->count);
        my_printf("  -> Nombres: ");
        display_numbers(curr->row);
        my_printf("\n");
        curr = curr->next;
    }
    my_printf("========================================\n");
}

void destroy_script(script_data_t **datas)
{
    script_data_t *curr = NULL;
    script_data_t *next = NULL;

    if (!datas || !(*datas))
        return;
    curr = *datas;
    while (curr) {
        next = curr->next;
        destroy_script_data(curr);
        curr = next;
    }
    *datas = NULL;
}

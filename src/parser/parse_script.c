/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools to parse script
*/

#include "my_radar.h"

int parse_script(const char *script_name, script_data_t **datas)
{
    FILE *script_file = fopen(script_name, "r");
    char *line = NULL;
    size_t len = 0;
    int len_line = 0;
    int result = SUCCESS;

    if (!script_file)
        return (ERROR_FILE_OPEN);
    while (getline(&line, &len, script_file) != -1) {
        len_line = my_strlen(line);
        if (len_line > 0 && line[len_line - 1] == '\n')
            line[len_line - 1] = '\0';
        my_printf("%s\n", line);
        if (add_script_data(datas, line)) {
            result = ERROR_PARSE_DATA;
            break;
        }
    }
    if (line)
        free(line);
    if (script_file)
        fclose(script_file);
    return (result);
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
        for (int i = 0; i < curr->row->count; i++) {
            my_printf("%d", curr->row->numbers[i]);
            if (i < curr->row->count - 1)
                my_printf(" | ");
        }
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

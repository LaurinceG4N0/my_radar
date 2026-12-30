/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Header's parser
*/

#ifndef PARSER_H
    #define PARSER_H
    #define SUCCESS 0
    #define ERROR_FILE_OPEN 1
    #define ERROR_PARSE_DATA 2
    #define ERROR_ARGS 3
    #define ERROR_RADAR 4

typedef struct script_row_s {
    char letter;
    int *numbers;
    int count;
} script_row_t;

typedef struct script_data_s {
    script_row_t *row;
    struct script_data_s *next;
} script_data_t;

/* SCRIPT_ROW_T'S FUNCTIONS */
script_row_t *create_script_row(char *line);
void parse_aircraft(char **line, script_row_t **row);
void parse_tower(char **line, script_row_t **row);
int validate_script_row(script_row_t *row);
void destroy_script_row(script_row_t *row);

/* SCRIPT_DATA'S FUNCTIONS */
script_data_t *create_script_data(char *line);
int add_script_data(script_data_t **datas, char *line);
void destroy_script_data(script_data_t *data);

int parse_script(const char *script_name, script_data_t **datas);
void display_script(script_data_t *datas);
void destroy_script(script_data_t **datas);

#endif

#ifndef EMPLOYE_H
#define EMPLOYE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <json-c/json.h>
int read_rfid();

/* JSON file operations - thread.c */
struct json_object *parse_json_file(const char *filename);
int save_json_file(const char *filename,
		struct json_object *root);

/* Input functions - valid.c */
void read_input(const char *prompt,
		char *buffer, size_t size);

int validate_id(const char *input);
int validate_name(const char *input);
int validate_mobile(const char *input);
int validate_age(const char *input);

/* Employee operations - employe.c */
void query_employee(struct json_object *root);
int modify_employee(struct json_object *root);
int add_employee(struct json_object *root);
int delete_employee(struct json_object *root);

/* Menu - main.c */
int display_menu(void);

#endif


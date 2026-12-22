#include "employe.h"

/* Read and parse JSON file */
struct json_object *parse_json_file(const char *filename)
{
	FILE *fp = fopen(filename, "r");

	if (fp == NULL)
	{
		/* Create a new JSON file if it does not exist */
		struct json_object *root = json_object_new_object();
		struct json_object *employees = json_object_new_array();

		json_object_object_add(root, "employees", employees);

		if (save_json_file(filename, root) != 0)
		{
			json_object_put(root);
			return NULL;
		}

		return root;
	}

	fclose(fp);

	struct json_object *root = json_object_from_file(filename);

	if (root == NULL)
	{
		printf("Error: Unable to parse JSON file.\n");
		return NULL;
	}

	struct json_object *employees;

	if (!json_object_object_get_ex(root, "employees", &employees) ||
			!json_object_is_type(employees, json_type_array))
	{
		printf("Error: Invalid employee JSON structure.\n");
		json_object_put(root);
		return NULL;
	}

	return root;
}

/* Save JSON data into file */
int save_json_file(const char *filename,
		struct json_object *root)
{
	int result = json_object_to_file_ext(
			filename,
			root,
			JSON_C_TO_STRING_PRETTY
			);

	if (result != 0)
	{
		printf("Error: Unable to save JSON file.\n");
		return -1;
	}

	printf("Employee data saved successfully.\n");
	return 0;
}


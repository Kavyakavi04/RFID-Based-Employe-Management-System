#include "employe.h"

/* Find employee using Employee ID */
static int find_employee(struct json_object *root, int id)
{
	struct json_object *employees;
	struct json_object *emp;
	struct json_object *id_obj;

	json_object_object_get_ex(root, "employees", &employees);

	int count = json_object_array_length(employees);

	for (int i = 0; i < count; i++)
	{
		emp = json_object_array_get_idx(employees, i);

		if (json_object_object_get_ex(emp, "employee_ID", &id_obj))
		{
			if (json_object_get_int(id_obj) == id)
			{
				return i;
			}
		}
	}

	return -1;
}


/* Display employee details */
static void display_employee(struct json_object *emp)
{
	struct json_object *details;
	struct json_object *contact;

	json_object_object_get_ex(
			emp, "employee_details", &details);

	json_object_object_get_ex(
			details, "contact_details", &contact);

	printf("\n========== EMPLOYEE DETAILS ==========\n");

	printf("Employee ID : %d\n",
			json_object_get_int(
				json_object_object_get(emp, "employee_ID")));

	printf("Name        : %s\n",
			json_object_get_string(
				json_object_object_get(details, "name")));

	printf("Age         : %s\n",
			json_object_to_json_string_ext(
				json_object_object_get(details, "age"),
				JSON_C_TO_STRING_PLAIN));

	printf("Mobile      : %s\n",
			json_object_get_string(
				json_object_object_get(contact, "Mobile_number")));

	printf("Email       : %s\n",
			json_object_get_string(
				json_object_object_get(contact, "email")));

	printf("Address     : %s\n",
			json_object_get_string(
				json_object_object_get(contact, "address")));

	printf("======================================\n");
}


/* Get valid existing Employee ID */
static int get_existing_id(struct json_object *root)
{
	char input[100];
	int id;

	while (1)
	{
		printf("\nEnter Employe ID:");
		/*read_input("Enter Employee ID: ",
				input, sizeof(input));

		if (!validate_id(input))
		{
			printf("Invalid employee ID.\n");
			continue;
		}*/

		id = read_rfid();

		if (find_employee(root, id) == -1)
		{
			printf("Employee ID doesn't exist.\n");
			continue;
		}

		printf("Employee ID exists.\n");

		return id;
	}
}


/* OPTION 1: Query Employee Data */
void query_employee(struct json_object *root)
{
	int id = get_existing_id(root);

	int index = find_employee(root, id);

	struct json_object *employees;

	json_object_object_get_ex(
			root, "employees", &employees);

	struct json_object *emp =
		json_object_array_get_idx(employees, index);

	display_employee(emp);

	char input[10];

	read_input("\nPress Enter to return to menu...",
			input, sizeof(input));
}


/* OPTION 2: Modify Employee Data */
int modify_employee(struct json_object *root)
{
	int id = get_existing_id(root);

	struct json_object *employees;

	json_object_object_get_ex(
			root, "employees", &employees);

	int index = find_employee(root, id);

	struct json_object *emp =
		json_object_array_get_idx(employees, index);

	struct json_object *details =
		json_object_object_get(emp, "employee_details");

	struct json_object *contact =
		json_object_object_get(details, "contact_details");

	printf("\nOnly mobile number and address can be changed.\n");

	printf("Employee Name: %s\n",
			json_object_get_string(
				json_object_object_get(details, "name")));

	char mobile[100];
	char address[300];
	char choice[20];

	while (1)
	{
		/* Mobile number validation */
		do
		{
			read_input("Enter new mobile number: ",
					mobile, sizeof(mobile));

			if (!validate_mobile(mobile))
			{
				printf("Invalid mobile number. "
						"Enter exactly 10 digits.\n");
			}

		} while (!validate_mobile(mobile));

		/* Get new address */
		read_input("Enter new address: ",
				address, sizeof(address));

		if (address[0] == '\0')
		{
			printf("Address cannot be empty.\n");
			continue;
		}

		printf("\nNew Mobile  : %s\n", mobile);
		printf("New Address : %s\n", address);

		read_input("Proceed? (Y/N/E): ",
				choice, sizeof(choice));

		if (choice[0] == 'Y' || choice[0] == 'y')
		{
			json_object_object_add(
					contact,
					"Mobile_number",
					json_object_new_string(mobile));

			json_object_object_add(
					contact,
					"address",
					json_object_new_string(address));

			printf("\nEmployee details updated successfully.\n");

			display_employee(emp);

			return 1;
		}
		else if (choice[0] == 'N' || choice[0] == 'n')
		{
			printf("Enter the details again.\n");
			continue;
		}
		else
		{
			printf("Returning to main menu.\n");
			return 0;
		}
	}
}


/* OPTION 3: Add Employee Data */
int add_employee(struct json_object *root)
{
	char input[100];
	char name[100];
	char mobile[100];
	char address[300];

	int id;

	/* Employee ID validation */
	while (1)
	{
		printf("Enter new Employe ID:");
		/*read_input("Enter new Employee ID: ",
				input, sizeof(input));

		if (!validate_id(input))
		{
			printf("Invalid employee ID.\n");
			continue;
		}*/

		id = atoi(input);

		if (find_employee(root, id) != -1)
		{
			printf("Employee ID already exists.\n");
			continue;
		}

		break;
	}

	/* Employee name validation */
	do
	{
		read_input("Enter employee name: ",
				name, sizeof(name));

		if (!validate_name(name))
		{
			printf("Invalid name. Use English alphabets only.\n");
		}

	} while (!validate_name(name));

	/* Mobile number validation */
	do
	{
		read_input("Enter mobile number: ",
				mobile, sizeof(mobile));

		if (!validate_mobile(mobile))
		{
			printf("Mobile number should be exactly 10 digits.\n");
		}

	} while (!validate_mobile(mobile));

	/* Age validation */
	do
	{
		read_input("Enter employee age: ",
				input, sizeof(input));

		if (!validate_age(input))
		{
			printf("Invalid age. Enter age between 18 and 100.\n");
		}

	} while (!validate_age(input));

	double age = strtod(input, NULL);

	/* Address */
	read_input("Enter employee address: ",
			address, sizeof(address));

	if (address[0] == '\0')
	{
		printf("Address cannot be empty.\n");
		return 0;
	}

	/* Automatically generate email */
	char email[150];

	snprintf(email, sizeof(email),
			"%s@maven-silicon.com", name);

	/* Create JSON objects */
	struct json_object *emp =
		json_object_new_object();

	struct json_object *details =
		json_object_new_object();

	struct json_object *contact =
		json_object_new_object();

	/* Add Employee ID */
	json_object_object_add(
			emp,
			"employee_ID",
			json_object_new_int(id));

	/* Add employee details */
	json_object_object_add(
			details,
			"name",
			json_object_new_string(name));

	json_object_object_add(
			details,
			"age",
			json_object_new_double(age));

	/* Add contact details */
	json_object_object_add(
			contact,
			"Mobile_number",
			json_object_new_string(mobile));

	json_object_object_add(
			contact,
			"email",
			json_object_new_string(email));

	json_object_object_add(
			contact,
			"address",
			json_object_new_string(address));

	/* Connect JSON objects */
	json_object_object_add(
			details,
			"contact_details",
			contact);

	json_object_object_add(
			emp,
			"employee_details",
			details);

	/* Insert into employee array */
	struct json_object *employees;

	json_object_object_get_ex(
			root, "employees", &employees);

	json_object_array_add(employees, emp);

	printf("\nEmployee added successfully!\n");

	display_employee(emp);

	return 1;
}


/* OPTION 4: Delete Employee Data */
int delete_employee(struct json_object *root)
{
	int id = get_existing_id(root);

	struct json_object *employees;

	json_object_object_get_ex(
			root, "employees", &employees);

	int index = find_employee(root, id);

	struct json_object *emp =
		json_object_array_get_idx(employees, index);

	/* Display before deleting */
	display_employee(emp);

	char choice[20];

	read_input("\nAre you sure you want to delete? (Y/N): ",
			choice, sizeof(choice));

	if (choice[0] == 'Y' || choice[0] == 'y')
	{
		json_object_array_del_idx(
				employees, index, 1);

		printf("\nEmployee details for employee ID %d "
				"have been deleted.\n", id);

		return 1;
	}

	printf("Deletion cancelled.\n");

	return 0;
}


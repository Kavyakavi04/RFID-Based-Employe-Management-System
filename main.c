#include "employe.h"
#include "rfid.h"

#define FILE_NAME "employe.json"
int read_rfid()
{

	int rfid;
	rfid = rfid_main();
	printf("%d",rfid);
	printf("Received RFID %d\n",rfid);
	return rfid;
}

/* Display main menu */
int display_menu(void)
{
	char choice[20];

	printf("\n====================================\n");
	printf(" EMPLOYEE DATA MANAGEMENT SYSTEM\n");
	printf("====================================\n");

	printf("1. Query Employee Data\n");
	printf("2. Update Employee Data\n");
	printf("3. Add Employee Data\n");
	printf("4. Delete Employee Data\n");
	printf("5. Exit\n");

	read_input("Enter your option: ",
			choice, sizeof(choice));

	if (strcmp(choice, "1") == 0) return 1;
	if (strcmp(choice, "2") == 0) return 2;
	if (strcmp(choice, "3") == 0) return 3;
	if (strcmp(choice, "4") == 0) return 4;
	if (strcmp(choice, "5") == 0) return 5;

	return 0;
}

/* Main function */
int main(void)
{
	struct json_object *root;

	/* Load JSON file */
	root = parse_json_file(FILE_NAME);

	if (root == NULL)
	{
		printf("Unable to initialize employee database.\n");
		return 1;
	}

	int option;
	int result;

	while (1)
	{
		option = display_menu();

		switch (option)
		{
			case 1:
				query_employee(root);
				break;

			case 2:
				result = modify_employee(root);

				if (result)
					save_json_file(FILE_NAME, root);

				break;

			case 3:
				result = add_employee(root);

				if (result)
					save_json_file(FILE_NAME, root);

				break;

			case 4:
				result = delete_employee(root);

				if (result)
					save_json_file(FILE_NAME, root);

				break;

			case 5:
				printf("\nThank you for using Employee Management System!\n");

				json_object_put(root);

				return 0;

			default:
				printf("Invalid option. Please select 1 to 5.\n");
		}
	}
}


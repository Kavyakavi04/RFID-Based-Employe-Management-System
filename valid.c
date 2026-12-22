#include "employe.h"

/* Read user input safely */
void read_input(const char *prompt, char *buffer, size_t size)
{
	printf("%s", prompt);

	if (fgets(buffer, size, stdin) == NULL)
	{
		buffer[0] = '\0';
		return;
	}

	size_t len = strlen(buffer);

	if (len > 0 && buffer[len - 1] == '\n')
	{
		buffer[len - 1] = '\0';
	}
	else
	{
		int ch;
		while ((ch = getchar()) != '\n' && ch != EOF);
	}
}

/* Employee ID validation */
int validate_id(const char *input)
{
	if (input == NULL || input[0] == '\0')
		return 0;

	for (int i = 0; input[i] != '\0'; i++)
	{
		if (!isdigit((unsigned char)input[i]))
			return 0;
	}

	errno = 0;
	char *end;
	long id = strtol(input, &end, 10);

	return errno == 0 && *end == '\0' &&
		id > 0 && id <= INT_MAX;
}

/* Employee name validation */
int validate_name(const char *input)
{
	if (input == NULL || input[0] == '\0')
		return 0;

	int has_letter = 0;

	for (int i = 0; input[i] != '\0'; i++)
	{
		if (isalpha((unsigned char)input[i]))
		{
			has_letter = 1;
		}
		else if (input[i] != ' ')
		{
			return 0;
		}
	}

	return has_letter;
}

/* Mobile number validation */
int validate_mobile(const char *input)
{
	if (input == NULL || strlen(input) != 10)
		return 0;

	for (int i = 0; input[i] != '\0'; i++)
	{
		if (!isdigit((unsigned char)input[i]))
			return 0;
	}

	return 1;
}

/* Age validation */
int validate_age(const char *input)
{
	if (input == NULL || input[0] == '\0')
		return 0;

	errno = 0;
	char *end;

	double age = strtod(input, &end);

	if (end == input || *end != '\0' ||
			errno == ERANGE || !isfinite(age))
		return 0;

	return age >= 18.0 && age <= 100.0;
}


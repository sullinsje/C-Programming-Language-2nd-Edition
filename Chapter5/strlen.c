#include <stdio.h>

int strlen(char *s) 
{
	int n;
	for (n = 0; *s != '\0'; s++)
		n++;
	return n;
}

int main(int argc, char *argv[])
{
	char *s;
	int len;
	
	if (argc < 2)
	{
		printf("Usage: %s <string>\n", argv[0]);
		return 1;
	}

	s = argv[1];
	len = strlen(s);

	printf("String length: %d\n", len);
	return 0;
}



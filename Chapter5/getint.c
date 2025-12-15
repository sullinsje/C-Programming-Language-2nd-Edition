#include <ctype.h>
#include <stdio.h>

#define BUFSIZE 100

char buf[BUFSIZE]; /* buffer for ungetch */
int bufp = 0; /* next free position in buf */

int getch(void) /* get a (possibly pushed-back) character */
{
	return (bufp > 0) ? buf[--bufp] : getchar();
}

void ungetch(int c) /* push character back on input */
{
	if (bufp >= BUFSIZE)
		printf("ungetch: too many characters\n");
	else
		buf[bufp++] = c;
}

/* getint: get next int from input and store in *pn */
int getint(int *pn) 
{
	int c, sign, d;
	while (isspace(c = getch())) /* skip white space */
		;
	if (!isdigit(c) && c != EOF && c != '+' && c != '-')
	{
		ungetch(c); /* it is not a number */
		return 0;
	}
	sign = (c == '-') ? -1 : 1; 
	if (c == '+' || c == '-')
		d = c;
		c = getch();
		if (!isdigit(c)) {
			if (c != EOF)
				ungetch(c);
			ungetch(d);
			return 0;
		}

	for (*pn = 0; isdigit(c); c = getch())
		*pn = 10 * *pn + (c - '0');
	*pn *= sign;
	if (c != EOF)
		ungetch(c);
	return c;
}

int main()
{
	int n;
	int status;

	printf("Enter numbers:\n");

	while((status = getint(&n)) != EOF) 
	{
		if (status > 0) printf("Read integer: %d\n", n);
		else if(status == 0) 
		{
			int bad_char = getch();
			printf("Skipping bad character: '%c'\n", bad_char);
		}
	}

	printf("End of input");
	return 0;
}

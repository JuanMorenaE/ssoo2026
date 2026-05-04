#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "definitions.h"

Bigint *bigint_new(const char *text) {
	if (text == NULL || !is_decimal_string(text))
		return NULL;

	Bigint *ptr = malloc(sizeof(Bigint));

	ptr->sign = 1;

	int skipChars = 0;
	while (text[skipChars] == '0' && text[skipChars + 1])
		skipChars++;

	int numberLength = strlen(text) - skipChars;
	ptr->digits = malloc(numberLength);

	for(int i = 0; i < numberLength; i++)
		ptr->digits[numberLength - 1 - i] = text[skipChars + i] - '0';
	
	ptr->len = numberLength;
	ptr->sign = 1;

	return ptr;
}


void bigint_print(const Bigint *n) {
	if (n == NULL || n->len == 0)
		return;
	
	for(int i = n->len - 1; i >= 0; i--)
		printf("%d", n->digits[i]);

	printf("\n");
}


void bigint_free(Bigint *n) {
	if (n == NULL)
		return;

	free(n->digits);
	free(n);
}


Bigint *bigint_add(const Bigint *a, const Bigint *b) {
	int maxLen = bigint_max_len(a, b);
	int carry = 0;

	char *result = malloc((maxLen + 2) * sizeof(char));
	result[maxLen + 1] = '\0';

	for (int i = 0; i < maxLen; i++) {
		char digitA = bigint_digit_at(a, i);
		char digitB = bigint_digit_at(b, i);

		int sum = digitA + digitB + carry;
		int digit = sum % 10;

		carry = (sum > 9) ? 1 : 0;

		result[maxLen - i] = digit + '0';
	}

	result[0] = carry + '0';
	return bigint_new(result);
}


int is_decimal_string(const char *text) {
	if (text == NULL || *text == '\0')
		return 0;

	while (*text) {
		if (*text < '0' || *text > '9')
			return 0;
		text++;
	}

	return 1;
}


int bigint_max_len(const Bigint *a, const Bigint *b) {
	return (a->len > b->len) ? a->len : b->len;
}


char bigint_digit_at(const Bigint *n, int pos) {
	if (pos >= n->len)
		return 0;

	return n->digits[pos];
}


bool is_valid_operation(char *operation) {
	if (operation == NULL || *operation == '\0')
		return false;

	if (strcmp(operation, "sumar") == 0)
		return true;

	return false;
}


int main(int argc, char *argv[]) {
	if (argc < 4) {
		fprintf(stderr, "ERROR: Se necesitan al menos 4 argumentos. Sintaxis: ent <operacion> <numero1> <numero2> ... <numeroN>\n");
		exit(1);
	}

	if (!is_valid_operation(argv[1])) {
		fprintf(stderr, "ERROR: '%s' no es una operacion valida. Las operaciones validas son: 'sumar'.\n", argv[1]);
		exit(1);
	}

	Bigint *last_result = bigint_new("0");

	for (int i = 2; i < argc; i++) {
		char *argument = argv[i];
		Bigint *operand = bigint_new(argument);
	
		if (operand == NULL) {
			fprintf(stderr, "ERROR: '%s' no es un operando valido. Todos los operandos deben ser enteros positivos.\n", argument);
			exit(1);
		}

		Bigint *temp = bigint_add(last_result, operand);
		
		bigint_free(last_result);
		bigint_free(operand);
		
		last_result = temp;
	}

	bigint_print(last_result);

	bigint_free(last_result);

	exit(0);
}

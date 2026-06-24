#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "bigint.h"

bool is_valid_operation(char *operation) {
	if (operation == NULL || *operation == '\0')
		return false;

	return (
		strcmp(operation, "sumar") == 0 || 
		strcmp(operation, "multiplicar") == 0 || 
		strcmp(operation, "restar") == 0
	);
}

int main(int argc, char *argv[]) {
	if (argc < 4) {
		fprintf(stderr, "ERROR: Se necesitan al menos 4 argumentos. Sintaxis: ent <operacion> <numero1> <numero2> ... <numeroN>\n");
		exit(1);
	}

	if (!is_valid_operation(argv[1])) {
		fprintf(stderr, "ERROR: '%s' no es una operacion valida. Las operaciones validas son: 'sumar', 'restar' y 'multiplicar'.\n", argv[1]);
		exit(1);
	}

	Bigint *last_result = NULL;

	for (int i = 2; i < argc; i++) {
		if (last_result == NULL) {
			last_result = bigint_new(argv[i]);
			if (last_result == NULL) {
				fprintf(stderr, "ERROR: '%s' no es un operando valido. Todos los operandos deben ser enteros positivos.\n", argv[i]);
				exit(1);
			}
			continue;
		}
		char *argument = argv[i];
		Bigint *operand = bigint_new(argument);
	
		if (operand == NULL) {
			fprintf(stderr, "ERROR: '%s' no es un operando valido. Todos los operandos deben ser enteros positivos.\n", argument);
			exit(1);
		}

		Bigint *temp;
		if (strcmp(argv[1], "sumar") == 0)
    			temp = bigint_add(last_result, operand);
		else if (strcmp(argv[1], "restar") == 0)
   			temp = bigint_sub(last_result, operand);
		else
    			temp = bigint_mul(last_result, operand);

		
		bigint_free(last_result);
		bigint_free(operand);
		
		last_result = temp;
	}

	bigint_print(last_result);

	bigint_free(last_result);

	exit(0);
}

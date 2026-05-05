#include "types.h"

/**
 * Crea un Bigint a partir de una cadena de texto valida. 
 * 
 * @param text Cadena que contiene el numero decimal.
 *
 * @return Puntero a un Bigint valido si la conversion es correcta. NULL si hay error de formato o memoria.
 */
Bigint *bigint_new(const char *text);


/**
 * Imprime el numero en formato decimal en la salida estandar.
 *
 * @param n Puntero a un Bigint.
 */
void bigint_print(const Bigint *n);


/**
 * Libera la memoria asociada a un Bigint.
 *
 * @param n Puntero a un Bigint.
 */
void bigint_free(Bigint *n);


/**
 * Calcula la suma de dos Bigint.
 * 
 * @param a Primer operando.
 * @param b Segundo operando.
 *
 * @return Puntero al resultado. NULL en caso de error.
 */
Bigint *bigint_add(const Bigint *a, const Bigint *b);

Bigint *bigint_add_abs(const Bigint *a, const Bigint *b);

Bigint *bigint_sub(const Bigint *a, const Bigint *b);

Bigint *bigint_sub_abs(const Bigint *a, const Bigint *b);

Bigint *bigint_mul(const Bigint *a, const Bigint *b);

int bigint_compare_abs(const Bigint *a, const Bigint *b);


/**
 *  Verifica si una cadena representa un entero no negativo valido en base decimal.
 *
 * @param text Cadena a validar.
 *
 * @return 1 si la cadena contiene solo caracteres entre '0' y '9' y no es vacia. 0 en caso contrario.
 */
int is_decimal_string(const char *text);


/**
 * Devuelve la mayor longitud entre dos Bigint.
 *
 * @param a Primer operando.
 * @param b Segundo operando.
 * 
 * @return La mayor de las dos ongitudes.
 */
int bigint_max_len(const Bigint *a, const Bigint *b);


/**
 * Obtiene el digito en una posicion dada. Si la posicion excede la longitud del numero, devuelve 0.
 *
 * @param n Puntero a un Bigint.
 * @param pos posicion (empezando en 0)
 * 
 * @return Valor del digito (0-9), o 0 si esta fuera de rango.
 */
char bigint_digit_at(const Bigint *n, int pos);


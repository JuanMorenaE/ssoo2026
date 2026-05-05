#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bigint.h"

Bigint *bigint_new(const char *text) {
	if (text == NULL)
	        return NULL;
	
	Bigint *ptr = malloc(sizeof(Bigint));
	
	int sign = 1;
	if (text[0] == '-') {
  		sign = -1;
  		text++;  
	} else if(text[0] == '+')
		text++;
	
	if (text == NULL || !is_decimal_string(text))
		return NULL;

	int skipChars = 0;
	while (text[skipChars] == '0' && text[skipChars + 1])
		skipChars++;

	int numberLength = strlen(text) - skipChars;
	ptr->digits = malloc(numberLength * sizeof(char));

	for (int i = 0; i < numberLength; i++)
		ptr->digits[numberLength - 1 - i] = text[skipChars + i] - '0';
	
	ptr->len = numberLength;
	ptr->sign = sign;

	return ptr;
}


void bigint_print(const Bigint *n) {
	if (n == NULL || n->len == 0)
		return;
	
	if (n->sign == -1)
		printf("-");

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
	if (a->sign == b->sign){
		Bigint *res = bigint_add_abs(a, b);
		res->sign = a->sign;
		return res;
	}

	int cmp = bigint_compare_abs(a, b);

	if (cmp == 0)
		return bigint_new("0");

	if (cmp > 0) {
        	Bigint *res = bigint_sub_abs(a, b);
        	res->sign = a->sign;
        	return res;
    	} else {
        	Bigint *res = bigint_sub_abs(b, a);
        	res->sign = b->sign;
        	return res;
    	}
}


Bigint *bigint_add_abs(const Bigint *a, const Bigint *b) {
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


int bigint_compare_abs(const Bigint *a, const Bigint *b) {
	if (a->len > b->len)
		return 1;

	if (b->len > a->len)
		return -1;

	for (int i =  a->len-1;  i >= 0; i--) {
		if (bigint_digit_at(a, i) > bigint_digit_at(b, i))
				return 1;

		if (bigint_digit_at(b, i) > bigint_digit_at(a, i))
				return -1;
	}

	return 0;
}


Bigint *bigint_sub(const Bigint *a, const Bigint *b) {
	Bigint negB = *b;
    negB.sign *= -1;
    return bigint_add(a, &negB);
}


Bigint *bigint_sub_abs(const Bigint *a, const Bigint *b) {
    int maxLen = a->len;
    int borrow = 0;
	
    char *result = malloc((maxLen + 1) * sizeof(char));
	result[maxLen] = '\0';

    for (int i = 0; i < maxLen; i++) {
        int digitA = bigint_digit_at(a, i);
        int digitB = bigint_digit_at(b, i);

        int current = digitA - digitB - borrow;

        if (current < 0) {
            current += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        result[maxLen - i - 1] = current + '0';
    }

    return bigint_new(result);
}


Bigint *bigint_mul(const Bigint *a, const Bigint *b) {
	int *result = malloc((a->len + b->len) * sizeof(int));

	for (int i = 0; i < a->len + b->len; i++)
    		result[i] = 0;

	for (int i = 0; i < b->len; i++){
		for (int j = 0; j < a->len; j++){
			result[i+j]+= bigint_digit_at(a, j)*bigint_digit_at(b, i);
		}
	}

	for (int i = 0; i < b->len+a->len -1; i++){
		result [i+1] += result[i] / 10;
		result[i] = result[i] % 10;	
	}
	
	char *str = malloc(a->len + b->len + 1);
	for (int i = 0; i < a->len + b->len; i++) {
		    str[i] = result[a->len + b->len -1 - i] + '0';
	}

	str[a->len + b->len] = '\0';
	Bigint *res = bigint_new(str);
	res->sign = (a->sign == b->sign) ? 1 : -1;
	
	free(result);
	free(str);

	return res;    
}

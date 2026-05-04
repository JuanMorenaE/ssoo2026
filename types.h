typedef struct {
	char *digits;	// Decimal digits 0..9, stored in reverse order.
	int len;	// Number of digits.
	int sign;	// 1 for positive, -1 for negative.
} Bigint;

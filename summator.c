#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

enum { MAX_LEN = 25 };

int digit_to_int(char ch) { return ch - '0'; }

char i_to_digit(int ch) { return ch + '0'; }

bool clear_input_stream() {            // очистка потока и проверка очищалось ли что то
	int c;
	bool unread = false;
	while ((c = getchar()) != '\n' && c != EOF) {
		unread = true; 
	}
	return unread;
}

bool valid_value(char *value, int size) {
	for (int i = 0; i < size; i++) {
		if ((value[i] < '0') || (value[i] > '9')) {
			return false;
      		}
	}
	return true;
}

int main(int argc, char *argv[]) {

//интерактивная версия 
	char *value1 = malloc(MAX_LEN);
	char *value2 = malloc(MAX_LEN);
	if ((value1 == NULL || value2 == NULL)) {
		return 1; 
	}

	char fmt[15];
	sprintf(fmt, "%%%ds", MAX_LEN - 3);

	char *value_tmp = NULL;
	char answer[MAX_LEN] = {};
	int a = 0;
	int b = 0;
	int sum = 0;
	int digit = 0;
	char digit_str[MAX_LEN] = {};  // строка для накопления единиц (не сумма!). Она не может быть длиннее самой длинной строки
	int size_tmp = 0;
	int diff = 0;
	int size_val1 = 0;
	int size_val2 = 0;
	int pos = 0;
	bool cleaning_in = false;

	while (1) {	
		value_tmp = NULL;
		memset(answer, 0, MAX_LEN);
		memset(digit_str, 0, MAX_LEN);
		a = 0;
		b = 0;
		sum = 0;
		digit = 0;
		size_tmp = 0;
		diff = 0;
		size_val1 = 0;
		size_val2 = 0;
		pos = 0;

		while (1) {
			printf("Введите первое слогаемое (не более %d символов) и нажмите ввод (Выход - q):\n", MAX_LEN - 3); 
			scanf(fmt, value1);
			cleaning_in = clear_input_stream();
			if (value1[0] == 'q') {
				free(value1);
				free(value2);
				return 1;
			}
			size_val1 = strlen(value1);
			if (!valid_value(value1, size_val1)) {
				printf("Введены не допустимые символы\n");
				continue;
			}
			if (cleaning_in) {
				printf("Введено более %d символов, оставлены первые %d\n", MAX_LEN - 3, MAX_LEN - 3);
			}
			break;
		}

		while (1) {
			printf("Введите второе слогаемое (не более %d символов) и нажмите ввод (Выход - q):\n", MAX_LEN - 3); 
			scanf(fmt, value2);
			cleaning_in = clear_input_stream();
			if (value2[0] == 'q') {
				free(value1);
				free(value2);
				return 1;
			}
			size_val2 = strlen(value2);
			if (!valid_value(value2, size_val2)) {
				printf("Введены не допустимые символы\n");
				continue;
			}
			if (cleaning_in) {
				printf("Введено более %d символов, оставлены первые %d\n", MAX_LEN - 3, MAX_LEN - 3);
			}
			break;
		}

		// Более длинное число должно быть в size_val1. Если это не так меняем
		// местами
		if (size_val1 < size_val2) {
			size_tmp = size_val1;
			size_val1 = size_val2;
			size_val2 = size_tmp;

			value_tmp = value1;
			value1 = value2;
			value2 = value_tmp;
		}

		diff = size_val1 - size_val2;

		pos = MAX_LEN - 1;

		// цикл складывает по одному числу, двигаясь в обратном внаправлении с конца
		// и заканчивается после сложения первой цифры длинного числа
		for (int i = size_val1 - 1; i >= 0; --i) {
			a = digit_to_int(value1[i]);
			if ((i - diff) >= 0) { // проверка: не кончилось ли короткое число.
				b = digit_to_int(value2[i - diff]);
			} else {
				b = 0;
			}

			sum = a + b + digit;

			if (sum < 10) { // в ответ попадает единственная цифра
				if (pos > 1) {
					pos--;
					answer[pos] = i_to_digit(sum);
					digit_str[pos - 1] = ' ';
				}
				digit = 0;
				// иначе в ответ попадает только вторая цифра
			} else {
				if (pos > 1) {
					pos--;
					answer[pos] = i_to_digit(sum - 10);
					digit_str[pos - 1] = '1';
				}
				digit = 1;
			}

			sum = 0;
		}
		// если после сложения последней цифры длинного числа digit = 1, то
		// добавляем единицу в answer
		if (digit > 0) {
			if (pos > 1) {
				pos--;
				answer[pos] = '1';
			}
		}
		
		printf("\n");
		printf("%*s\n", size_val1, digit_str + pos);
		printf(" %*s\n", size_val1, value1);
		printf("+%*s\n", size_val1, value2);
		for (int i = 0; i <= size_val1; i++) {
			printf("-");
		}
		printf("\n");
		if (digit > 0) {
			printf("%*s\n", size_val1, answer + pos);
		} else {
			printf(" %*s\n", size_val1, answer + pos);
		}
		printf("\n");
	}
}

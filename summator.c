#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_LEN = 25 };

int digit_to_int(char ch) { return ch - '0'; }

char i_to_digit(int ch) { return ch + '0'; }

void clear_input_stream() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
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
	char exit_question = '\0';

	do {
		printf("Введите первое слогаемое (не более %d символов) и нажмите ввод:\n", MAX_LEN - 3); 
		scanf(fmt, value1);
		clear_input_stream();
		printf("Введите второе слогаемое (не более %d символов) и нажмите ввод:\n", MAX_LEN - 3); 
		scanf(fmt, value2);
		clear_input_stream();

		if (((value1[0] < '0') || (value1[0] > '9')) || ((value2[0] < '0') || (value2[0] > '9'))) {
			printf("Введены не допустимые символы\n");
			return 1;
		}

		char *value_tmp = 0;
		char answer[MAX_LEN] = {};
		int a = 0;
		int b = 0;
		int sum = 0;
		int digit = 0;
		char digit_str[MAX_LEN] = {};  // строка для накопления единиц (не сумма!). Она не может быть длиннее самой длинной строки
		int size_tmp = 0;
		int diff = 0;

		int size_val1 = strlen(value1);
		int size_val2 = strlen(value2);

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

		int pos = MAX_LEN - 1;

		// цикл складывает по одному числу, двигаясь в обратном внаправлении с конца
		// и заканчивается после сложения первой цифры длинного числа
		// завязать цикл на коротком числе конечно можно, только после цикла придётся копировать в дополнительном цикле то что осталось от длинного числа в ответ. 
		// А в данном варианте ответ формируется в одном цикле, что легко читается - всегда суммируются одни и те же переменные, просто когда короткое число кончается
		// на его место подставляется ноль. Такова задумка=)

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
		printf("Нажмите 'Ввод' для продолжения или 'q' для выхода:\n"); 
		exit_question = getchar();
	} while (exit_question != 'q');
	free(value1);
	free(value2);
}

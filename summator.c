#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {MAX_LEN = 25};

int digit_to_int(char ch) { 
    return ch - '0';
}

char i_to_digit(int ch) { 
    return ch + '0'; 
}

int main(int argc, char *argv[]) {
   
    if (argc != 3) {
        printf("Не верное количество аргументов\n");
        return 1;
    }

    if ((argv[1][0] == '-') || (argv[2][0] == '-')) {
        printf("Числа со знаком не допустимы\n");
        return 1; 
    }
    char *value1 = argv[1];
    char *value2 = argv[2];
    char *value_tmp = 0;
    char answer[MAX_LEN] = {};
    int a = 0;
    int b = 0;
    int sum = 0;
    int digit = 0;
    char digit_str[MAX_LEN] = {};
    int size_val1 = 0;
    int size_val2 = 0;
    int size_tmp = 0;
    int diff = 0;

    size_val1 = strlen(value1);
    size_val2 = strlen(value2);

// Более длинное число должно быть в size_val1. Если это не так меняем местами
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
    answer[pos] = '\0';
    digit_str[pos] = '\0';

   // цикл складывает по одному числу, двигаясь в обратном внаправлении с конца и заканчивается после сложения первой цифры длинного числа 
    for(int i = size_val1 - 1; i >= 0; --i) {
        a = digit_to_int(value1[i]);
        if ((i - diff) >= 0) {                      // проверка: не кончилось ли короткое число
            b = digit_to_int(value2[i - diff]); 
        } else {
            b = 0; 
            }

        sum = a + b + digit;
        
        if (sum < 10) {                             // в ответ попадает единственная цифра
            if (pos > 1) {
                pos--;
                answer[pos] = i_to_digit(sum);
                digit_str[pos - 1] = ' '; 
            } else {
                printf("Переполнение буфера\n");
                return 1; 
                }
            digit = 0;
                                                    //иначе в ответ попадает только вторая цифра
        } else {
            if (pos > 1) {
                pos--;
                answer[pos] = i_to_digit(sum - 10);
                digit_str[pos - 1] = '1'; 
            } else {
                printf("Переполнение буфера\n");
                return 1; 
                }
            digit = 1;
            }

        sum = 0;
    }
        // если после сложения последней цифры длинного числа digit = 1, то добавляем единицу в anwer
    if (digit > 0) {
        if (pos > 1) {
            pos--;
            answer[pos] = '1'; 
        } else {
            printf("Переполнение буфера\n");
            return 1; 
            } 
    }

    printf("%*s\n", size_val1, digit_str + pos);
    printf(" %*s\n", size_val1, value1);
    printf("+%*s\n", size_val1, value2);
    for(int i = 0; i <= size_val1; i++) {
        printf("-"); 
    }
    printf("\n");
    if (digit > 0) {
        printf("%*s\n", size_val1, answer + pos); 
    } else {
        printf(" %*s\n", size_val1, answer + pos); 
        }


}


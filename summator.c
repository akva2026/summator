#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// void out_argument(char *argument) {
//     for(int i = 0; *(argument+i) != '\0'; i++) {
//         if (*(argument+i+1) != '\0') {
//             printf("'%c' ", *(argument+i));
//         } else {
//             printf("'%c'", *(argument+i));
//         }
//     }
// }


 //   123456789
    // +      1234
    // -----------
    //   123458023
 
    //       11
    //       456
    //      + 78
    //      ----
    //       534

    // 18446744073709551616 = 9223372036854775808 + 9223372036854775808
    int digit_to_int(char ch) {
    return ch - '0';
    }
// добавляет необходимое кол во нулей в начало строки
    void add_null(char value[], int distinct) {

        char buf[25] = {};
        // strcpy(buf, value);

        // for(int i = 0; i < distinct; ++i) {
        //     value[i] = '0';
        // }
        
        // for(int i = 0; buf[i] != '\0' i++) {
        //     value[i+distinct] = buf[i];
        // }
        // value[strlen(value) + distinct + 1] = '\0';
        for(int i = 0; i < distinct; ++i) {
            strcat(buf, "0");
        }
        strcat(buf, value);
        strcpy(value, buf);
        // printf("%s\n%s\n", value, buf);
    }

int main(int argc, char *argv[]) {
   
    if (argc != 3) {
        printf("fuuuuu");
        return 1;
    }
    char *value1 = argv[1];
    char *value2 = argv[2];
    char *value_tmp = 0;
    char answer[25] = {};
    int a = 0;
    int b = 0;
    int sum = 0;
    int digit = 0;
    char digit_str[25] = {};
    int size_val1 = 0;
    int size_val2 = 0;
    int size_tmp = 0;
    int distinct = 0;
    int max_size = 0;
    int diff = 0;
    // char c = '0';
    

    size_val1 = strlen(value1);
    size_val2 = strlen(value2);
    
// добавка нулей меньшему по количеству символов значению

   //     if (size_val1 < size_val2) {
    //        distinct = size_val2 - size_val1;
     //       add_null(value1, distinct);
          
   //     } else if(size_val2 < size_val1) {
    //        distinct = size_val1 - size_val2; // разница в колве цифр
     //       add_null(value2, distinct);

// нужно что бы число 1 было всегда большим чем число 2 (или равным ему), что бы последующие операции были одинаковыми
    if (size_val1 < size_val2) {
            size_tmp = size_val1;
            size_val1 = size_val2;
            size_val2 = size_tmp;

            value_tmp = value1;
            value1 = value2;
            value2 = value_tmp;
    }
            
    diff = size_val1 - size_val2;







        max_size = (size_val1 >= size_val2) ? size_val1 : size_val2;
        // printf("%d\n", max_size);
        for(int i = max_size - 1; i >= 0; --i) {
            a = digit_to_int(value1[i]);
            b = digit_to_int(value2[i]);

            sum = a + b + digit;
            sprintf(sum_str, "%d", sum);

            if (sum < 10) { //копируется единственная цифра
               memmove(answer + 1, answer, i+2); //i+2!!!!!
               answer[0] = sum_str[0];
            //    memcpy(answer, sum_str, 1);
           
            //    заполнение строки со значениями разряда
               memmove(digit_str + 1, digit_str, i+2); 
               digit_str[0] = ' ';
               sum = 0;
               digit = 0;
            //    копируется только вторая цифра
            } else { 
               memmove(answer + 1, answer, i+2);
               answer[0] = sum_str[1];
            //    memcpy(answer, sum_str + 1, 1);
               memmove(digit_str + 1, digit_str, i+2); 
               digit_str[0] = '1';
               digit++;
               sum = 0;
            }
                       
        }
        // если после последнего сложения разряд не пустой значит в начало переносится единица
        if(digit > 0) {
            memmove(answer + 1, answer, strlen(answer) + 1);
            answer[0] = '1';            
        }

        printf("%24s\n", digit_str);
        printf("%24s\n", value1);
        printf("%24s\n", value2);
        printf("-----------------\n");
        printf("%24s\n", answer);


        }

}


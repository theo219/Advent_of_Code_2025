#include <stdio.h>
#include <stdlib.h>


int next(int curr,int right, int n) {
    if (right == 1) return (curr + n) % 100;
    return (curr - n) % 100;
}

int main(void) {
    int c;
    int count = 0, password = 0;
    int pos = 50;
    static char line_buffer[4] = {0};
    while ((c=getchar()) != EOF) {
        if (c == '\n') {
            const int num = (line_buffer[(count-1) % 4] - '0') +
                        10 * (count>2) * (line_buffer[(count-2)%4] - '0') +
                        100 * (count>3) * (line_buffer[(count-3)%4] - '0');
            printf("NUM: %c%d\n",line_buffer[0],num);
            pos = next(pos, line_buffer[0] == 'R', num);
            printf("POS: %d\n",pos);
            password += 0 == pos;
            count = 0;
        } else {
            line_buffer[count] = (char) c;
            count++;
        }
    }
    printf("Password is: %d\n",password);
    return 0;
}

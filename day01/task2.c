//
// Created by theo on 12/1/25.
//

#include <stdio.h>

int zeros(int pos, int dir, int num) {
    const int extra_turns = num / 100;
    num %= 100;
    const int turn = (pos+dir*num<0 && pos !=0) || (pos + dir*num > 100);
    const int zero_pos = ((pos + dir*num) % 100) == 0;
    printf("Extra turns: %d, This turn: %d, Land on Zero: %d\n",extra_turns,turn,zero_pos);
    printf("sum: %d\n",extra_turns+turn+zero_pos);
    return extra_turns + turn + zero_pos;
}

int next(int curr,int dir, int n) {
    int rem = (curr + dir*n) % 100;
    return rem < 0 ? rem + 100 : rem;
}

int  main(void) {
    int c;
    int count = 0;
    static char line_buffer[4] = {0};
    int pos = 50, password = 0;

    while ((c=getchar()) != EOF) {
        if (c =='\n') {
            const int dir = line_buffer[0] == 'R' ? 1 : -1;
            const int num = (line_buffer[(count-1) % 4] - '0') +
                    10 * (count>2) * (line_buffer[(count-2) % 4] - '0') +
                    100 * (count>3) * (line_buffer[(count-3) % 4] - '0');
            printf("POS: %d NUM: %d DIR: %c\n",pos,num,line_buffer[0]);
            password += zeros(pos, dir, num);
            pos = next(pos, dir, num);
            count = 0;
        } else {
            line_buffer[count] = (char) c;
            count++;
            if (count == 5) return -1;
        }
    }
    printf("Password is: %d\n",password);
    return 0;
}
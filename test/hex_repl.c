
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main() {
    int len;
    long num;
    char buf[64] = {0};
    char *end;

    while (1) {
        printf("dec> ");

        if (fgets(buf, sizeof(buf), stdin) == NULL)
            break;

        buf[strcspn(buf, "\n")] = '\0';
        len = strlen(buf);

        if (!strcmp("exit", buf))
            break;

        // Kiem tra chuoi rong
        if (len == 0) {
            printf("Dec ?\n");
            continue;
        }

        // Kiem tra tat ca ky tu co phai chu so
        for (int i = 0; i < len; i++) {
            if (!isdigit((unsigned char)buf[i])) {
                printf("Dec ?\n");
                goto next;
            }
        }

        // Chuyen decimal sang so
        num = strtol(buf, &end, 10);

        // Kiem tra tran so
        if (*end != '\0') {
            printf("Dec ?\n");
            goto next;
        }

        printf("hex: %08lX\n", num);

        next:
        continue;
    }

    return 0;
}


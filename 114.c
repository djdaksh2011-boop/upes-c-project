#include <stdio.h>
#include <string.h>

int main() {
    char s[1000];
    int i, j, maxLength = 0;

    scanf("%s", s);

    int n = strlen(s);

    for (i = 0; i < n; i++) {
        int seen[256] = {0};
        int length = 0;

        for (j = i; j < n; j++) {
            if (seen[(unsigned char)s[j]] == 1)
                break;

            seen[(unsigned char)s[j]] = 1;
            length++;
        }

        if (length > maxLength)
            maxLength = length;
    }

    printf("%d", maxLength);

    return 0;
}
#include <stdio.h>
#include <string.h>

int main() {
    char str[1005];
    int count[26] = {0}; 
    if (scanf("%s", str) == EOF) return 0;

    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        count[str[i] - 'a']++; 
    }

    int max = 0;
    int min = 1005; 
    for (int i = 0; i < 26; i++) {
        if (count[i] > 0) { 
            if (count[i] > max) max = count[i];
            if (count[i] < min) min = count[i];
        }
    }
    printf("%d\n", max - min);

    return 0;
}
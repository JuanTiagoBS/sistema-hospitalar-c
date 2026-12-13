#include <stdio.h>
#include <stdlib.h>
#include "receb_text.h"

char *LerTexto(void) {
    char *texto = NULL;
    int c;
    size_t tam = 0;

    while ((c = getchar()) != '\n' && c != EOF) {
        char *temp = realloc(texto, (tam + 1) * sizeof(char));

        if (temp == NULL) {
            free(texto);
            return NULL;
        }

        texto = temp;
        texto[tam] = (char)c;
        tam++;
    }

    char *temp = realloc(texto, (tam + 1) * sizeof(char));

    if (temp == NULL) {
        free(texto);
        return NULL;
    }

    texto = temp;
    texto[tam] = '\0';

    return texto;
}

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINEA 1000

int es_palabra_reservada(char *palabra, char *token) {
    if (strcmp(palabra, "true") == 0 || strcmp(palabra, "TRUE") == 0) {
        strcpy(token, "PR_TRUE");
        return 1;
    }
    if (strcmp(palabra, "false") == 0 || strcmp(palabra, "FALSE") == 0) {
        strcpy(token, "PR_FALSE");
        return 1;
    }
    if (strcmp(palabra, "null") == 0 || strcmp(palabra, "NULL") == 0) {
        strcpy(token, "PR_NULL");
        return 1;
    }
    return 0;
}

int es_numero(char *cadena) {
    int i = 0;
    int tiene_punto = 0;
    int tiene_exponente = 0;

    if (cadena[0] == '\0') {
        return 0;
    }

    while (cadena[i] != '\0') {
        if (isdigit(cadena[i])) {
            i++;
        } else if (cadena[i] == '.' && !tiene_punto && !tiene_exponente) {
            tiene_punto = 1;
            i++;

            if (!isdigit(cadena[i])) {
                return 0;
            }
        } else if ((cadena[i] == 'e' || cadena[i] == 'E') && !tiene_exponente) {
            tiene_exponente = 1;
            i++;

            if (cadena[i] == '+' || cadena[i] == '-') {
                i++;
            }

            if (!isdigit(cadena[i])) {
                return 0;
            }
        } else {
            return 0;
        }
    }

    return 1;
}

int main(int argc, char *argv[]) {
    FILE *entrada, *salida;
    char linea[MAX_LINEA];
    int i, j;
    int error;

    if (argc != 3) {
        printf("Uso: %s archivo_entrada archivo_salida\n", argv[0]);
        return 1;
    }

    entrada = fopen(argv[1], "r");
    if (entrada == NULL) {
        printf("No se pudo abrir el archivo de entrada\n");
        return 1;
    }

    salida = fopen(argv[2], "w");
    if (salida == NULL) {
        printf("No se pudo crear el archivo de salida\n");
        fclose(entrada);
        return 1;
    }

    while (fgets(linea, MAX_LINEA, entrada) != NULL) {
        i = 0;
        error = 0;
        int primer_token = 1;

        /* conservar indentación inicial */
        while (linea[i] == ' ' || linea[i] == '\t') {
            fputc(linea[i], salida);
            i++;
        }

        while (linea[i] != '\0' && linea[i] != '\n') {

            if (linea[i] == ' ' || linea[i] == '\t') {
                i++;
                continue;
            }

            if (linea[i] == '{') {
                if (!primer_token) {
                    fprintf(salida, " ");
                }
                fprintf(salida, "L_LLAVE");
                primer_token = 0;
                i++;
            }
            else if (linea[i] == '}') {
                if (!primer_token) {
                    fprintf(salida, " ");
                }
                fprintf(salida, "R_LLAVE");
                primer_token = 0;
                i++;
            }
            else if (linea[i] == '[') {
                if (!primer_token) {
                    fprintf(salida, " ");
                }
                fprintf(salida, "L_CORCHETE");
                primer_token = 0;
                i++;
            }
            else if (linea[i] == ']') {
                if (!primer_token) {
                    fprintf(salida, " ");
                }
                fprintf(salida, "R_CORCHETE");
                primer_token = 0;
                i++;
            }
            else if (linea[i] == ',') {
                if (!primer_token) {
                    fprintf(salida, " ");
                }
                fprintf(salida, "COMA");
                primer_token = 0;
                i++;
            }
            else if (linea[i] == ':') {
                if (!primer_token) {
                    fprintf(salida, " ");
                }
                fprintf(salida, "DOS_PUNTOS");
                primer_token = 0;
                i++;
            }
            else if (linea[i] == '"') {
                j = i + 1;

                while (linea[j] != '"' && linea[j] != '\0' && linea[j] != '\n') {
                    j++;
                }

                if (linea[j] == '"') {
                    if (!primer_token) {
                        fprintf(salida, " ");
                    }
                    fprintf(salida, "STRING");
                    primer_token = 0;
                    i = j + 1;
                } else {
                    error = 1;
                    break;
                }
            }
            else if (isdigit(linea[i])) {
                char numero[100];
                int k = 0;

                while (isdigit(linea[i]) || linea[i] == '.' || linea[i] == 'e' ||
                       linea[i] == 'E' || linea[i] == '+' || linea[i] == '-') {
                    numero[k] = linea[i];
                    k++;
                    i++;
                }
                numero[k] = '\0';

                if (es_numero(numero)) {
                    if (!primer_token) {
                        fprintf(salida, " ");
                    }
                    fprintf(salida, "NUMBER");
                    primer_token = 0;
                } else {
                    error = 1;
                    break;
                }
            }
            else if (isalpha(linea[i])) {
                char palabra[100];
                char token[20];
                int k = 0;

                while (isalpha(linea[i])) {
                    palabra[k] = linea[i];
                    k++;
                    i++;
                }
                palabra[k] = '\0';

                if (es_palabra_reservada(palabra, token)) {
                    if (!primer_token) {
                        fprintf(salida, " ");
                    }
                    fprintf(salida, "%s", token);
                    primer_token = 0;
                } else {
                    error = 1;
                    break;
                }
            }
            else {
                error = 1;
                break;
            }
        }

        if (error) {
            fprintf(salida, "ERROR_LEXICO");
        }

        fprintf(salida, "\n");
    }

    fclose(entrada);
    fclose(salida);

    return 0;
}
#include <stdio.h>
#include <ctype.h>  // Para isalpha() y tolower()
#include <stdlib.h> // Para qsort

typedef struct {
    char letra;
    int frecuencia;
} LetraFrecuencia;

typedef struct {
    char lOriginal;
    char lNueva;
} NuevoAbece;

void imprimirTexto(char *txt);
void contarLetras(char *txt, LetraFrecuencia lf[]);
int comparar(const void *a, const void *b);
void nuevoAbece(LetraFrecuencia lf[], NuevoAbece na[]);
void imprimirNA(NuevoAbece na[]);
void descifrarTexto(char *txt, char *descTxt, NuevoAbece na[]);
void sustituir(char *txt, char *descTxt, NuevoAbece na[]);


int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("La llamada correcta es: %s descifrable descifrado\n", argv[0]);
        return -1;
    }

    printf("Este es el contenido a descifrar:\n\n");
    imprimirTexto(argv[1]);

    // Contar letras
    LetraFrecuencia lf[26];
    contarLetras(argv[1], lf); 
    
    // Crear nuevo abecedario
    NuevoAbece na[26];
    nuevoAbece(lf,na);
    
    descifrarTexto(argv[1], argv[2], na);
    
    sustituir(argv[1], argv[2], na);

    return 0;
}
//===================================Susituir===================================
void sustituir(char *txt, char *descTxt, NuevoAbece na[]){
    char e; char lOriginal; char lNueva;
    do {
        printf("\n\n¿Quieres cambiar alguna letra? (S/N)\n>>");
        scanf(" %c", &e);
    } while(tolower(e) != 's' && tolower(e) != 'n');
    
    while(tolower(e) == 's') {
        printf("\n\n¿Qué letra quieres cambiar? (del descifrado)\n>>");
        scanf(" %c", &lOriginal);
        printf("\n\n¿Por cuál?\n>>");
        scanf(" %c", &lNueva);
        
        for (int i = 0; i < 26; i++) {
            if (tolower(lOriginal) == na[i].lNueva) {
                na[i].lNueva = toupper(lNueva);
                break;
            }
        }
        
        descifrarTexto(txt, descTxt,na);
        
        do {
            printf("\n\n¿Quieres cambiar alguna letra más? (S/N)\n>>");
           scanf(" %c", &e);
        } while(tolower(e) != 's' && tolower(e) != 'n');
    }
    imprimirNA(na);
}
//===================================Descifrar con NuevoAbece===================================
void descifrarTexto(char *txt, char *descTxt, NuevoAbece na[]){
    FILE *entrada = fopen(txt, "r");
    FILE *salida = fopen(descTxt, "w");
    if (!salida) {
        perror("Error al abrir archivo de salida");
        fclose(entrada);
        return;
    }
    
    int c;
    while ((c = fgetc(entrada)) != EOF) {
        char c_lower = tolower(c);
        int traducido = 0;

        // Buscar en el abecedario si la letra está
        for (int i = 0; i < 26; i++) {
            if (c_lower == na[i].lOriginal) {
                char nueva = na[i].lNueva;
                fputc(nueva, salida);
                traducido = 1;
                break;
            }
        }

        // Si no se encontró traducción, dejar el carácter original
        if (!traducido) {
            fputc(c, salida);
        }
    }

    fclose(entrada);
    fclose(salida);
    printf("\n\nTexto SIN modificar:\n\n");
    imprimirTexto(txt);
    printf("\n\nTexto MODIFICADO:\n\n");
    imprimirTexto(descTxt);
}
//===================================Imprimir Nuevo Abecedario===================================
void imprimirNA(NuevoAbece na[]){
    printf("\nNuevo abecedario:\n");
    for (int i = 0; i < 26; i++) {
        printf("%c: %c\n", na[i].lOriginal, na[i].lNueva);
    }
  }
//===================================Nuevo Abecedario===================================
void nuevoAbece(LetraFrecuencia lf[], NuevoAbece na[]) {
    char frecCast[] = "eaolsndruitcpmyqbhgfvjnzxkw";
    for (int i = 0; i < 26; i++) { //Montar abece
        na[i].lOriginal = lf[i].letra;
        na[i].lNueva = frecCast[i];
    }
    imprimirNA(na);
}

//===================================Contar letras===================================
void contarLetras(char *txt, LetraFrecuencia lf[]) {
    for (int i = 0; i < 26; i++) { //Inicializar
        lf[i].letra = 'a' + i;
        lf[i].frecuencia = 0;
    }

    char caracter;
    FILE *archivo = fopen(txt, "r");

    while ((caracter = fgetc(archivo)) != EOF) {
        if (isalpha(caracter)) {
            caracter = tolower(caracter);
            lf[caracter - 'a'].frecuencia++;
        }
    }
    
    qsort(lf, 26, sizeof(LetraFrecuencia), comparar);
    
    fclose(archivo);
    
    printf("\nFrecuencia de letras:\n");
    for (int i = 0; i < 26; i++) {
        printf("%c: %d\n", lf[i].letra, lf[i].frecuencia);
    }
}

int comparar(const void *a, const void *b) {
    LetraFrecuencia *lf1 = (LetraFrecuencia *)a;
    LetraFrecuencia *lf2 = (LetraFrecuencia *)b;
    return lf2->frecuencia - lf1->frecuencia;  // Orden descendente
}

//===================================Auxiliar Imprimir Texto===================================
void imprimirTexto(char *txt) {
    FILE *archivo = fopen(txt, "r");
    if (archivo == NULL) {
        perror("No se pudo abrir el archivo");
        return;
    }

    int c;
    while ((c = fgetc(archivo)) != EOF) {
        printf("%c", c);
    }

    fclose(archivo);
}


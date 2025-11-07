#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_PROD 10
#define MAX_NOM  30
void limpiarNuevaLinea(char *s){
    size_t n = strlen(s);
    if(n > 0 && s[n-1] == '\n') s[n-1] = '\0';
}
void leerLinea(const char *prompt, char *dest, int tam){
    while(1){
        printf("%s", prompt);
        if(fgets(dest, tam, stdin) == NULL){
            clearerr(stdin);
            continue;
        }
        limpiarNuevaLinea(dest);
        if(dest[0] == '\0'){
            printf("Entrada vacía. Intenta de nuevo.\n");
            continue;
        }
        break;
    }
}
int leerEnteroRango(const char *prompt, int min, int max){
    char linea[128];
    int x;
    while(1){
        printf("%s", prompt);
        if(fgets(linea, sizeof(linea), stdin) == NULL){
            clearerr(stdin);
            continue;
        }
        if(sscanf(linea, "%d", &x) == 1 && x >= min && x <= max){
            return x;
        }
        printf("Valor inválido. Debe ser un entero entre %d y %d.\n", min, max);
    }
}

float leerFloatNoNeg(const char *prompt){
    char linea[128];
    float v;
    while(1){
        printf("%s", prompt);
        if(fgets(linea, sizeof(linea), stdin) == NULL){
            clearerr(stdin);
            continue;
        }
        if(sscanf(linea, "%f", &v) == 1 && v >= 0.0f){
            return v;
        }
        printf("Valor inválido. Ingresa un número (>= 0).\n");
    }
}
void ingresarProductos(char nombres[][MAX_NOM], float precios[], int n){
    for(int i = 0; i < n; i++){
        char tmp[MAX_NOM];
        printf("\nProducto %d/%d\n", i+1, n);
        leerLinea("Nombre (hasta 29 caracteres): ", tmp, sizeof(tmp));
        tmp[MAX_NOM-1] = '\0';
        strncpy(nombres[i], tmp, MAX_NOM);
        nombres[i][MAX_NOM-1] = '\0';

        precios[i] = leerFloatNoNeg("Precio: ");
    }
}

float calcularTotal(const float precios[], int n){
    float total = 0.0f;
    for(int i = 0; i < n; i++) total += precios[i];
    return total;
}

int indiceMasCaro(const float precios[], int n){
    int pos = 0;
    for(int i = 1; i < n; i++)
        if(precios[i] > precios[pos]) pos = i;
    return pos;
}

int indiceMasBarato(const float precios[], int n){
    int pos = 0;
    for(int i = 1; i < n; i++)
        if(precios[i] < precios[pos]) pos = i;
    return pos;
}

float calcularPromedio(const float precios[], int n){
    return (n > 0) ? (calcularTotal(precios, n) / n) : 0.0f;
}
int igualesCaseInsensitive(const char *a, const char *b){
    while(*a && *b){
        if(tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

int buscarProducto(char nombres[][MAX_NOM], int n, const char *buscado){
    for(int i = 0; i < n; i++){
        if(igualesCaseInsensitive(nombres[i], buscado)) return i;
    }
    return -1;
}
int main(void){
    int n = leerEnteroRango("¿Cuántos productos desea ingresar? (1-10): ", 1, MAX_PROD);

    char nombres[MAX_PROD][MAX_NOM];
    float precios[MAX_PROD];

    ingresarProductos(nombres, precios, n);

    printf("\n========== RESULTADOS ==========\n");
    float total = calcularTotal(precios, n);
    float prom  = calcularPromedio(precios, n);
    int iCaro   = indiceMasCaro(precios, n);
    int iBarato = indiceMasBarato(precios, n);

    printf("Total del inventario : %.2f\n", total);
    printf("Precio promedio      : %.2f\n", prom);
    printf("Más caro             : %s (%.2f)\n", nombres[iCaro], precios[iCaro]);
    printf("Más barato           : %s (%.2f)\n", nombres[iBarato], precios[iBarato]);
    char consulta[MAX_NOM];
    printf("\n----- BÚSQUEDA POR NOMBRE -----\n");
    leerLinea("Ingrese nombre a buscar: ", consulta, sizeof(consulta));
    int pos = buscarProducto(nombres, n, consulta);
    if(pos != -1){
        printf("Precio de %s: %.2f\n", nombres[pos], precios[pos]);
    } else {
        printf("Producto no encontrado.\n");
    }
    return 0;
}


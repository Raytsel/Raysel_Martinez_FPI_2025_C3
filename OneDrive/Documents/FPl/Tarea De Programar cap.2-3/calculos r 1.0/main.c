// =============================================
//  CALCULUS C - Calculadora Avanzada (Deluxe + Historial)
//  Universal GCC (Windows/Linux/macOS) - sin README
// =============================================

#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <string.h>

// Soporte multiplataforma para pausas/animaciones
#ifdef _WIN32
  #include <windows.h>
  #define usleep(x) Sleep((x)/1000)    // x en microsegundos -> ms
  #define sleep(x) Sleep((x)*1000)     // x en segundos -> ms
#else
  #include <unistd.h>                  // Linux/macOS
#endif

// ====== Colores ANSI ======
#define RESET   "\x1b[0m"
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN    "\x1b[36m"
#define BOLD    "\x1b[1m"

// ====== Prototipos ======
void limpiar_buffer(); // Nueva utilidad
void animacion_inicio();
void operaciones_basicas();
void numeros_complejos();
void operaciones_matrices();
void mostrar_historial();
void guardar_historial(const char *texto);

// ====== Variables globales ======
char historial[100][200];
int contador_historial = 0;

// =============================================
//  UTILIDAD: Limpieza de Buffer (Soluciona errores de entrada)
// =============================================
void limpiar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// =============================================
//  MAIN (Modificado para robustez)
// =============================================
int main() {
    int opcion;

    animacion_inicio();

    do {
        printf("\n%s%sMENU PRINCIPAL%s\n", BOLD, YELLOW, RESET);
        printf("%s[1]%s Operaciones basicas (double)\n", GREEN, RESET);
        printf("%s[2]%s Operaciones con numeros complejos\n", GREEN, RESET);
        printf("%s[3]%s Operaciones con matrices\n", GREEN, RESET);
        printf("%s[4]%s Ver historial de operaciones\n", GREEN, RESET);
        printf("%s[5]%s Salir\n", GREEN, RESET);
        printf("%sSeleccione una opcion:%s ", CYAN, RESET);

        // Manejo de entrada robusto en el menú principal
        if (scanf("%d", &opcion) != 1) {
            limpiar_buffer();
            opcion = 0; // Para activar el 'default'
        }

        switch (opcion) {
            case 1: operaciones_basicas(); break;
            case 2: numeros_complejos(); break;
            case 3: operaciones_matrices(); break;
            case 4: mostrar_historial(); break;
            case 5: printf("\n%sSaliendo del programa... ¡Hasta pronto!%s\n", MAGENTA, RESET); break;
            default: printf("%sOpcion invalida.%s\n", RED, RESET);
        }

    } while (opcion != 5);

    return 0;
}

// =============================================
//  ANIMACIÓN DE CARGA Y TÍTULO (Sin cambios)
// =============================================
void animacion_inicio() {
    printf("\n%s%s=============================================%s\n", CYAN, BOLD, RESET);
    printf("%s     INICIANDO CALCULUS R ...%s\n", RED, RESET);
    printf("%s=============================================%s\n", CYAN, RESET);

    printf("%sCargando componentes:%s\n", YELLOW, RESET);
    printf("[");
    for (int i = 0; i < 40; i++) {
        printf("%s#%s", GREEN, RESET);
        fflush(stdout);
        usleep(30000);
    }
    printf("] 100%%\n");

    printf("%s\nINICIO EXITOSO.%s\n\n", GREEN, RESET);
    sleep(1);
    printf("%s=============================================\n", CYAN);
    printf("%s     === CALCULUS R ===%s\n", BOLD, RESET);
    printf("%s=============================================%s\n\n", CYAN, RESET);
}

// =============================================
//  FUNCION HISTORIAL (Sin cambios)
// =============================================
void guardar_historial(const char *texto) {
    if (contador_historial < 100) {
        snprintf(historial[contador_historial], 200, "%s", texto);
        contador_historial++;
    }
}

void mostrar_historial() {
    printf("\n%s--- HISTORIAL DE OPERACIONES --- %s\n", YELLOW, RESET);
    if (contador_historial == 0) {
        printf("%sNo hay operaciones registradas.%s\n", RED, RESET);
        return;
    }
    for (int i = 0; i < contador_historial; i++) {
        printf("%s[%02d]%s %s\n", CYAN, i + 1, RESET, historial[i]);
    }
}

// =============================================
//  FUNCION 1: Operaciones basicas (Modificado)
// =============================================
void operaciones_basicas() {
    double a, b, resultado;
    int op;
    char buffer[200];

    printf("\n%s--- OPERACIONES BASICAS --- %s\n", YELLOW, RESET);
    printf("[1] Sumar\n[2] Restar\n[3] Multiplicar\n[4] Dividir\n");
    printf("Seleccione una operacion: ");
    if (scanf("%d", &op) != 1) {
        puts("Entrada invalida.");
        limpiar_buffer(); return;
    }

    printf("Ingrese el primer numero: ");
    if (scanf("%lf", &a) != 1) {
        puts("Entrada invalida.");
        limpiar_buffer(); return;
    }
    printf("Ingrese el segundo numero: ");
    if (scanf("%lf", &b) != 1) {
        puts("Entrada invalida.");
        limpiar_buffer(); return;
    }

    switch (op) {
        case 1:
            resultado = a + b;
            snprintf(buffer, 200, "Suma: %.2lf + %.2lf = %.2lf", a, b, resultado);
            break;
        case 2:
            resultado = a - b;
            snprintf(buffer, 200, "Resta: %.2lf - %.2lf = %.2lf", a, b, resultado);
            break;
        case 3:
            resultado = a * b;
            snprintf(buffer, 200, "Multiplicacion: %.2lf x %.2lf = %.2lf", a, b, resultado);
            break;
        case 4:
            if (b != 0) snprintf(buffer, 200, "Division: %.2lf / %.2lf = %.2lf", a, b, a / b);
            else snprintf(buffer, 200, "Error: Division entre cero");
            break;
        default:
            snprintf(buffer, 200, "Operacion invalida.");
    }

    printf("%s%s%s\n", GREEN, buffer, RESET);
    guardar_historial(buffer);
}

// =============================================
//  FUNCION 2: Números complejos (Modificado)
// =============================================
void numeros_complejos() {
    double a_real, a_imag, b_real, b_imag;
    double complex z1, z2, resultado;
    int op;
    char buffer[200];

    printf("\n%s--- NUMEROS COMPLEJOS --- %s\n", YELLOW, RESET);
    printf("[1] Sumar\n[2] Restar\n[3] Multiplicar\n[4] Dividir\n");
    printf("Seleccione una operacion: ");
    if (scanf("%d", &op) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }

    printf("Ingrese la parte real del primer numero: ");
    if (scanf("%lf", &a_real) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }
    printf("Ingrese la parte imaginaria del primer numero: ");
    if (scanf("%lf", &a_imag) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }
    printf("Ingrese la parte real del segundo numero: ");
    if (scanf("%lf", &b_real) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }
    printf("Ingrese la parte imaginaria del segundo numero: ");
    if (scanf("%lf", &b_imag) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }

    z1 = a_real + a_imag * I;
    z2 = b_real + b_imag * I;

    switch (op) {
        case 1: resultado = z1 + z2; snprintf(buffer, 200, "Complejos (Suma): %.2lf+%.2lfi", creal(resultado), cimag(resultado)); break;
        case 2: resultado = z1 - z2; snprintf(buffer, 200, "Complejos (Resta): %.2lf+%.2lfi", creal(resultado), cimag(resultado)); break;
        case 3: resultado = z1 * z2; snprintf(buffer, 200, "Complejos (Multiplicacion): %.2lf+%.2lfi", creal(resultado), cimag(resultado)); break;
        case 4:
            if (cabs(z2) != 0) { resultado = z1 / z2; snprintf(buffer, 200, "Complejos (Division): %.2lf+%.2lfi", creal(resultado), cimag(resultado)); }
            else snprintf(buffer, 200, "Error: Division compleja entre cero");
            break;
        default:
            snprintf(buffer, 200, "Operacion invalida.");
    }

    printf("%s%s%s\n", GREEN, buffer, RESET);
    guardar_historial(buffer);
}

// =============================================
//  FUNCION 3: Operaciones con matrices (Modificado)
// =============================================
void operaciones_matrices() {
    int n1, m1, n2, m2, i, j, k, op;
    char buffer[200];

    printf("\n%s--- OPERACIONES CON MATRICES --- %s\n", YELLOW, RESET);
    printf("[1] Sumar matrices\n[2] Restar matrices\n[3] Multiplicar matrices\n");
    printf("Seleccione una opcion: ");
    if (scanf("%d", &op) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }

    if (op == 1 || op == 2) {
        printf("Ingrese filas y columnas: ");
        if (scanf("%d %d", &n1, &m1) != 2) { puts("Entrada invalida."); limpiar_buffer(); return; }

        // VLA
        double A[n1][m1], B[n1][m1], R[n1][m1];

        printf("\nMatriz A (Ingrese %d elementos):\n", n1 * m1);
        for (i = 0; i < n1; i++)
            for (j = 0; j < m1; j++) if (scanf("%lf", &A[i][j]) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }

        printf("\nMatriz B (Ingrese %d elementos):\n", n1 * m1);
        for (i = 0; i < n1; i++)
            for (j = 0; j < m1; j++) if (scanf("%lf", &B[i][j]) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }

        for (i = 0; i < n1; i++)
            for (j = 0; j < m1; j++)
                R[i][j] = (op == 1) ? A[i][j] + B[i][j] : A[i][j] - B[i][j];

        snprintf(buffer, 200, "Operacion de matrices %s realizada (%dx%d)", op == 1 ? "Suma" : "Resta", n1, m1);
        guardar_historial(buffer);

        printf("\n%sResultado:%s\n", GREEN, RESET);
        for (i = 0; i < n1; i++) {
            for (j = 0; j < m1; j++) printf("%8.2lf ", R[i][j]);
            printf("\n");
        }

    } else if (op == 3) {
        printf("Filas y columnas de A (ej: 2 3): ");
        if (scanf("%d %d", &n1, &m1) != 2) { puts("Entrada invalida."); limpiar_buffer(); return; }
        printf("Filas y columnas de B (ej: 3 2): ");
        if (scanf("%d %d", &n2, &m2) != 2) { puts("Entrada invalida."); limpiar_buffer(); return; }

        if (m1 != n2) {
            printf("%sError:%s No se pueden multiplicar (columnas A != filas B).\n", RED, RESET);
            return;
        }

        // VLA
        double A[n1][m1], B[n2][m2], R[n1][m2];

        printf("\nMatriz A (Ingrese %d elementos):\n", n1 * m1);
        for (i = 0; i < n1; i++)
            for (j = 0; j < m1; j++) if (scanf("%lf", &A[i][j]) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }

        printf("\nMatriz B (Ingrese %d elementos):\n", n2 * m2);
        for (i = 0; i < n2; i++)
            for (j = 0; j < m2; j++) if (scanf("%lf", &B[i][j]) != 1) { puts("Entrada invalida."); limpiar_buffer(); return; }

        for (i = 0; i < n1; i++)
            for (j = 0; j < m2; j++) R[i][j] = 0;

        for (i = 0; i < n1; i++)
            for (j = 0; j < m2; j++)
                for (k = 0; k < m1; k++)
                    R[i][j] += A[i][k] * B[k][j];

        snprintf(buffer, 200, "Multiplicacion de matrices (%dx%d x %dx%d)", n1, m1, n2, m2);
        guardar_historial(buffer);

        printf("\n%sResultado:%s\n", GREEN, RESET);
        for (i = 0; i < n1; i++) {
            for (j = 0; j < m2; j++) printf("%8.2lf ", R[i][j]);
            printf("\n");
        }
    } else {
        printf("%sOpcion no valida.%s\n", RED, RESET);
    }
}


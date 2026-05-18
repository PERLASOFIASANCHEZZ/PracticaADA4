#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_TREE_HT 100

// Estructura para el nodo del árbol de Huffman
struct NodoHuffman {
    char caracter;
    unsigned frecuencia;
    struct NodoHuffman *izq, *der;
};

// Estructura para el Min-Heap
struct MinHeap {
    unsigned capacidad;
    unsigned tamano;
    struct NodoHuffman** arreglo;
};

// Función para crear un nuevo nodo
struct NodoHuffman* nuevoNodo(char caracter, unsigned frecuencia) {
    struct NodoHuffman* nodo = (struct NodoHuffman*)malloc(sizeof(struct NodoHuffman));
    nodo->izq = nodo->der = NULL;
    nodo->caracter = caracter;
    nodo->frecuencia = frecuencia;
    return nodo;
}

// Funciones del Min-Heap
struct MinHeap* crearMinHeap(unsigned capacidad) {
    struct MinHeap* minHeap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
    minHeap->tamano = 0;
    minHeap->capacidad = capacidad;
    minHeap->arreglo = (struct NodoHuffman**)malloc(minHeap->capacidad * sizeof(struct NodoHuffman*));
    return minHeap;
}

void intercambiarNodo(struct NodoHuffman** a, struct NodoHuffman** b) {
    struct NodoHuffman* t = *a;
    *a = *b;
    *b = t;
}

void minHeapify(struct MinHeap* minHeap, int idx) {
    int menor = idx;
    int izq = 2 * idx + 1;
    int der = 2 * idx + 2;
    if (izq < minHeap->tamano && minHeap->arreglo[izq]->frecuencia < minHeap->arreglo[menor]->frecuencia)
        menor = izq;
    if (der < minHeap->tamano && minHeap->arreglo[der]->frecuencia < minHeap->arreglo[menor]->frecuencia)
        menor = der;
    if (menor != idx) {
        intercambiarNodo(&minHeap->arreglo[menor], &minHeap->arreglo[idx]);
        minHeapify(minHeap, menor);
    }
}

struct NodoHuffman* extraerMinimo(struct MinHeap* minHeap) {
    struct NodoHuffman* temp = minHeap->arreglo[0];
    minHeap->arreglo[0] = minHeap->arreglo[minHeap->tamano - 1];
    --minHeap->tamano;
    minHeapify(minHeap, 0);
    return temp;
}

void insertarMinHeap(struct MinHeap* minHeap, struct NodoHuffman* nodo) {
    ++minHeap->tamano;
    int i = minHeap->tamano - 1;
    while (i && nodo->frecuencia < minHeap->arreglo[(i - 1) / 2]->frecuencia) {
        minHeap->arreglo[i] = minHeap->arreglo[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->arreglo[i] = nodo;
}

struct NodoHuffman* construirArbolHuffman(char caracteres[], int frecuencias[], int tamano) {
    struct NodoHuffman *izq, *der, *padre;
    struct MinHeap* minHeap = crearMinHeap(tamano);
    for (int i = 0; i < tamano; ++i)
        insertarMinHeap(minHeap, nuevoNodo(caracteres[i], frecuencias[i]));

    while (minHeap->tamano != 1) {
        izq = extraerMinimo(minHeap);
        der = extraerMinimo(minHeap);
        padre = nuevoNodo('$', izq->frecuencia + der->frecuencia);
        padre->izq = izq;
        padre->der = der;
        insertarMinHeap(minHeap, padre);
    }
    struct NodoHuffman* raiz = extraerMinimo(minHeap);
    free(minHeap->arreglo);
    free(minHeap);
    return raiz;
}

char tablaCodigos[MAX_CHARS][MAX_TREE_HT];

void generarCodigos(struct NodoHuffman* raiz, int ruta[], int top) {
    if (raiz->izq) {
        ruta[top] = 0;
        generarCodigos(raiz->izq, ruta, top + 1);
    }
    if (raiz->der) {
        ruta[top] = 1;
        generarCodigos(raiz->der, ruta, top + 1);
    }
    if (!(raiz->izq) && !(raiz->der)) {
        int i;
        for (i = 0; i < top; i++)
            tablaCodigos[(unsigned char)raiz->caracter][i] = ruta[i] + '0';
        tablaCodigos[(unsigned char)raiz->caracter][i] = '\0';
    }
}

void decodificar(char* bits, struct NodoHuffman* raiz, char* destino) {
    struct NodoHuffman* actual = raiz;
    int i = 0, d = 0;
    while (bits[i] != '\0') {
        actual = (bits[i] == '0') ? actual->izq : actual->der;
        if (actual->izq == NULL && actual->der == NULL) {
            destino[d++] = actual->caracter;
            actual = raiz;
        }
        i++;
    }
    destino[d] = '\0';
}

void liberarArbol(struct NodoHuffman* raiz) {
    if (raiz == NULL) return;
    liberarArbol(raiz->izq);
    liberarArbol(raiz->der);
    free(raiz);
}

int main() {
    const char* ruta_archivo = "mi_texto.txt"; 

    // 1. Leer archivo
    FILE* f_in = fopen(ruta_archivo, "r");
    if (!f_in) {
        printf("Error: No existe el archivo '%s'. Créalo antes de correr el programa.\n", ruta_archivo);
        return 1;
    }

    fseek(f_in, 0, SEEK_END);
    long tamano_archivo = ftell(f_in);
    fseek(f_in, 0, SEEK_SET);

    char* texto = (char*)malloc(tamano_archivo + 1);
    fread(texto, 1, tamano_archivo, f_in);
    texto[tamano_archivo] = '\0';
    fclose(f_in);

    // 2. Frecuencias
    int mapa_frecuencias[MAX_CHARS] = {0};
    for (int i = 0; texto[i] != '\0'; i++)
        mapa_frecuencias[(unsigned char)texto[i]]++;

    char caracteres[MAX_CHARS];
    int frecuencias[MAX_CHARS];
    int n = 0;
    for (int i = 0; i < MAX_CHARS; i++) {
        if (mapa_frecuencias[i] > 0) {
            caracteres[n] = (char)i;
            frecuencias[n] = mapa_frecuencias[i];
            n++;
        }
    }

    // 3. Árbol
    struct NodoHuffman* raiz = construirArbolHuffman(caracteres, frecuencias, n);

    // 4. Tabla de códigos (CORREGIDO: 'ruta' en lugar de 'ruda')
    int ruta[MAX_TREE_HT];
    memset(tablaCodigos, 0, sizeof(tablaCodigos));
    generarCodigos(raiz, ruta, 0);

    printf("\n[TABLA DE CÓDIGOS]\n");
    for (int i = 0; i < MAX_CHARS; i++) {
        if (tablaCodigos[i][0] != '\0')
            printf("'%c': %s\n", i, tablaCodigos[i]);
    }

    // 5. Codificar
    char* bits_salida = (char*)malloc(tamano_archivo * MAX_TREE_HT);
    bits_salida[0] = '\0';
    for (int i = 0; texto[i] != '\0'; i++)
        strcat(bits_salida, tablaCodigos[(unsigned char)texto[i]]);
    
    printf("\n[TEXTO CODIFICADO (BITS)]:\n%s\n", bits_salida);

    // 6. Decodificar y Verificar
    char* texto_recuperado = (char*)malloc(tamano_archivo + 1);
    decodificar(bits_salida, raiz, texto_recuperado);
    printf("\n[TEXTO DECODIFICADO]:\n%s\n", texto_recuperado);

    if (strcmp(texto, texto_recuperado) == 0)
        printf("\n--- VERIFICACIÓN: ÉXITO ---\n");

    free(texto);
    free(bits_salida);
    free(texto_recuperado);
    liberarArbol(raiz);
    return 0;
}
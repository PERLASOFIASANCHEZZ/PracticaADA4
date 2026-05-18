import heapq
import os

class NodoHuffman:
    def __init__(self, caracter, frecuencia):
        self.caracter = caracter
        self.frecuencia = frecuencia
        self.izq = None
        self.der = None

    # Definimos el operador 'menor que' para que el min-heap ordene por frecuencia
    def __lt__(self, otro):
        return self.frecuencia < otro.frecuencia

def calcular_frecuencias(texto):
    frecuencias = {}
    for caracter in texto:
        frecuencias[caracter] = frecuencias.get(caracter, 0) + 1
    return frecuencias

def construir_arbol(frecuencias):
    # Creamos las hojas y las metemos al min-heap
    heap = [NodoHuffman(car, frec) for car, frec in frecuencias.items()]
    heapq.heapify(heap)

    # Combinamos nodos hasta que solo quede la raíz
    while len(heap) > 1:
        nodo_izq = heapq.heappop(heap)
        nodo_der = heapq.heappop(heap)

        # El nodo padre tiene la suma de frecuencias y caracteres combinados (para debug)
        padre = NodoHuffman(None, nodo_izq.frecuencia + nodo_der.frecuencia)
        padre.izq = nodo_izq
        padre.der = nodo_der

        heapq.heappush(heap, padre)

    return heap[0] if heap else None

def generar_codigos(raiz, codigo_actual="", tabla_codigos=None):
    if tabla_codigos is None:
        tabla_codigos = {}

    if raiz is None:
        return tabla_codigos

    # Si es un nodo hoja, guardamos su código
    if raiz.caracter is not None:
        tabla_codigos[raiz.caracter] = codigo_actual

    generar_codigos(raiz.izq, codigo_actual + "0", tabla_codigos)
    generar_codigos(raiz.der, codigo_actual + "1", tabla_codigos)

    return tabla_codigos

def codificar(texto, tabla_codigos):
    return "".join(tabla_codigos[caracter] for caracter in texto)

def decodificar(bits, raiz):
    texto_decodificado = []
    nodo_actual = raiz
    
    for bit in bits:
        if bit == '0':
            nodo_actual = nodo_actual.izq
        else:
            nodo_actual = nodo_actual.der

        # Si llegamos a una hoja, encontramos un carácter
        if nodo_actual.izq is None and nodo_actual.der is None:
            texto_decodificado.append(nodo_actual.caracter)
            nodo_actual = raiz

    return "".join(texto_decodificado)

# --- FLUJO PRINCIPAL ---
if __name__ == "__main__":
    ruta_archivo = "ejemplo_huffman.txt"
    texto_original = "huffman algorithm implementation in python"
    
    # 1. Crear un archivo de prueba
    with open(ruta_archivo, "w", encoding="utf-8") as f:
        f.write(texto_original)
    
    print(f"--- Leyendo archivo desde: {ruta_archivo} ---")
    with open(ruta_archivo, "r", encoding="utf-8") as f:
        texto = f.read()
    
    if not texto:
        print("El archivo está vacío.")
    else:
        # 2. Calcular frecuencias
        frecuencias = calcular_frecuencias(texto)
        
        # 3. Construir árbol
        raiz = construir_arbol(frecuencias)
        
        # 4. Generar tabla de códigos
        # Caso especial si solo hay un carácter único en todo el texto
        if len(frecuencias) == 1:
            tabla_codigos = {list(frecuencias.keys())[0]: "0"}
        else:
            tabla_codigos = generar_codigos(raiz)
        
        print("\n[TABLA DE CÓDIGOS]")
        for car, cod in sorted(tabla_codigos.items(), key=lambda x: x[1]):
            print(f"'{car}': {cod}")
        
        # 5. Codificar
        bits_salida = codificar(texto, tabla_codigos)
        print(f"\n[TEXTO CODIFICADO (BITS)]:\n{bits_salida}")
        
        # 6. Decodificar y verificar
        texto_recuperado = decodificar(bits_salida, raiz)
        print(f"\n[TEXTO DECODIFICADO]:\n{texto_recuperado}")
        
        print("\n--- VERIFICACIÓN ---")
        if texto == texto_recuperado:
            print("¡Éxito! El texto decodificado coincide exactamente con el original.")
        else:
            print("Error: El texto decodificado no coincide.")
            
    # Limpieza del archivo creado
    if os.path.exists(ruta_archivo):
        os.remove(ruta_archivo)
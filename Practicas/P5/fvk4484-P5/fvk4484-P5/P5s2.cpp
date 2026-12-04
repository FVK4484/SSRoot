// Sesión 2
//--> desde aquí, código inicial para la práctica 5, sesión 2
#include <sslib/SSLib.h>
#include <locale.h>
using namespace ss;

#define DIR_DATOS _DIR_DATOS_PRUEBA_P4S2_POR_DEFECTO	// Datos de prueba de la P4
#define TEXTO_LINEA "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"

// Una línea de los archivos de prueba (C:\tmp\P4S2\prueba*.dat). Miden 74 bytes:
//   0000000000;0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ
struct LineaP4S2 {
	char numero[10];	// Número de la línea, con ceros a la izquierda (sin '\0')
	char separador;		// ';'
	char texto[62];		// TEXTO_LINEA (sin '\0')
	char fin;			// '\n'
};
static_assert(sizeof(LineaP4S2) == 74, "LineaP4S2 debe ocupar 74 bytes");
// Lo que hace falta para usar un archivo mapeado y para liberarlo después
struct ArchivoMapeado {
	HANDLE hArchivo;	// El archivo, abierto con CreateFileA
	HANDLE hMapa;		// El mapa del archivo, creado con CreateFileMappingA
	uint8_t* p;			// Dirección de la vista: el contenido del archivo
	int64_t tam;		// Tamaño del archivo, en bytes
};
// Cada una de estas funciones se usa o se completa en un ejercicio posterior
static bool Mapea(const char* ruta, bool paraEscribir, ArchivoMapeado* pAm);
static void Desmapea(ArchivoMapeado* pAm);
static void ImprimeLinea(const char* ruta, int64_t k);
static int64_t CuentaTextoMapa(const char* ruta, const char* texto);
static int64_t CuentaTextoBuffer(const char* ruta, const char* texto);
static void PrimeraLineaIncorrecta(const char* ruta);
static void InvierteBitMapa(const char* ruta, int64_t posicion, int bit);
static void OrdenaMapa(const char* ruta, bool inverso);

static Dbg dbg(true);
// Recuerde cambiar, en el código de la sesión 1, su función main por mainSesion1.
int main(int argc, char* argv[]) {
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>
	dbg.CheckError(argc < 2 || argc > 5, 1, "Número de argumentos incorrecto.\n");
	const char* opcion = argv[1];
	// Si no se indica una ruta, se usa prueba1000000.dat
	const char* ruta = argc > 2 ? argv[2] : DIR_DATOS "\\prueba1000000.dat";
	int64_t n = argc > 3 ? atoll(argv[3]) : 0;	// Número de línea o posición
	if (_stricmp(opcion, "/prueba") == 0) {
		dbg.CheckError(!dbg.P4S2_CreaDatosPrueba(), 2, "Error al crear los datos.");
		printf("\nDatos de prueba creados en: %s\n", DIR_DATOS);
	}
	else if (_stricmp(opcion, "/linea") == 0)
		ImprimeLinea(ruta, n);
	else if (_stricmp(opcion, "/cuenta") == 0) {	// /cuenta ruta [texto]
		const char* texto = argc > 3 ? argv[3] : "0123456789"; // Texto a buscar
		dbg.CronoInicio();
		int64_t veces = CuentaTextoMapa(ruta, texto);
		printf("Archivo mapeado: %lld veces (%.3f s)\n", veces, dbg.CronoLee());
		dbg.CronoInicio();
		veces = CuentaTextoBuffer(ruta, texto);
		printf("Con ReadFile:    %lld veces (%.3f s)\n", veces, dbg.CronoLee());
	}
	else if (_stricmp(opcion, "/comprueba") == 0) {
		PrimeraLineaIncorrecta(ruta);
	}
	else if (_stricmp(opcion, "/invertir") == 0) {
		InvierteBitMapa(ruta, n, 0);
	}
	else if (_stricmp(opcion, "/ordena") == 0) {	// /ordena ruta [inversa]
		bool inverso = argc > 3 && _stricmp(argv[3], "inversa") == 0;
		OrdenaMapa(ruta, inverso);
	}
	else
		dbg.CheckError(true, 4, "Opción desconocida: %s\n", opcion);
	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}




// Abre el archivo ruta y crea una vista de todo su contenido.
// Si paraEscribir es true, la vista permite modificar el archivo.
// Devuelve false si algo falla: en ese caso no hay nada que liberar.
bool Mapea(const char* ruta, bool paraEscribir, ArchivoMapeado* pAm) {
	pAm->hArchivo = INVALID_HANDLE_VALUE;
	pAm->hMapa = NULL;
	pAm->p = NULL;
	pAm->tam = 0;
	// Completar (Ejercicio 5.23): abrir el archivo y obtener su tamaño
	DWORD acceso = paraEscribir ? (GENERIC_READ | GENERIC_WRITE) : GENERIC_READ;
	pAm->hArchivo = CreateFileA(ruta, acceso, FILE_SHARE_READ, NULL,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (pAm->hArchivo == INVALID_HANDLE_VALUE)
		return false;

	// 2. Obtener su tamaño
	LARGE_INTEGER tam;
	if (!GetFileSizeEx(pAm->hArchivo, &tam)) {
		CloseHandle(pAm->hArchivo);
		pAm->hArchivo = INVALID_HANDLE_VALUE;
		return false;
	}
	pAm->tam = tam.QuadPart;
	// Completar (Ejercicio 5.23): crear el mapa con CreateFileMappingA.
	// 3. Crear el mapa con CreateFileMappingA
	DWORD proteccion = paraEscribir ? PAGE_READWRITE : PAGE_READONLY;
	pAm->hMapa = CreateFileMappingA(pAm->hArchivo, NULL, proteccion, 0, 0, NULL);
	if (pAm->hMapa == NULL) {
		CloseHandle(pAm->hArchivo);
		pAm->hArchivo = INVALID_HANDLE_VALUE;
		return false;
	}
	// Completar (Ejercicio 5.24): crear la vista con MapViewOfFile.
	DWORD accesoVista = paraEscribir ? FILE_MAP_WRITE : FILE_MAP_READ;
	pAm->p = (uint8_t*)MapViewOfFile(pAm->hMapa, accesoVista, 0, 0, 0);
	if (pAm->p == NULL) {
		CloseHandle(pAm->hMapa);
		pAm->hMapa = NULL;
		CloseHandle(pAm->hArchivo);
		pAm->hArchivo = INVALID_HANDLE_VALUE;
		return false;
	}

	return !dbg.CheckError(pAm->p == NULL, "Mapea: no se ha mapeado %s\n", ruta);
}
// Deshace lo que hizo Mapea.
void Desmapea(ArchivoMapeado* pAm) {
	// Completar (Ejercicio 5.24): deshacer la vista y cerrar.
}

// Imprime la línea k del archivo ruta, sin leer las anteriores.
void ImprimeLinea(const char* ruta, int64_t k) {
	ArchivoMapeado am;
	if (!Mapea(ruta, false, &am))
		return;
	const LineaP4S2* lineas = (const LineaP4S2*)am.p;	// El archivo es una matriz
	int64_t nLineas = am.tam / sizeof(LineaP4S2);		// Solo las completas
	if (k < 0 || k >= nLineas)
		printf("%s tiene %lld líneas: no hay línea %lld\n", ruta, nLineas, k);
	else {
		printf("Línea %lld, en el byte %lld del archivo y en la dirección %p:\n",
			k, k * (int64_t)sizeof(LineaP4S2), (const void*)&lineas[k]);
		printf("%.*s\n", (int)sizeof(LineaP4S2) - 1, (const char*)&lineas[k]);
	}
	Desmapea(&am);
}

// Devuelve cuántas veces aparece texto en el archivo ruta, con el archivo
// mapeado. Devuelve -1 si no se puede mapear el archivo.
int64_t CuentaTextoMapa(const char* ruta, const char* texto) {
	int64_t veces = 0;
	// Completar (Ejercicio 5.25)
	return veces;
}

// Lo mismo, leyendo con ReadFile en un buffer de 64 KB, como en la práctica 4.
int64_t CuentaTextoBuffer(const char* ruta, const char* texto) {
	const DWORD tamBuffer = 64 * 1024;
	size_t tam = strlen(texto);
	HANDLE hArchivo = CreateFileA(ruta, GENERIC_READ, FILE_SHARE_READ, NULL,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (dbg.CheckError(hArchivo == INVALID_HANDLE_VALUE, "No abre %s\n", ruta))
		return -1;
	uint8_t* buffer = new uint8_t[tamBuffer];
	int64_t veces = 0;
	DWORD leidos = 0;
	while (ReadFile(hArchivo, buffer, tamBuffer, &leidos, NULL) && leidos > 0)
		for (DWORD i = 0; i + tam <= leidos; i++)
			if (memcmp(buffer + i, texto, tam) == 0)
				veces++;
	delete[] buffer;
	CloseHandle(hArchivo);
	return veces;
}
// true si pLinea apunta a una línea k como la escribió la práctica 4
static bool LineaCorrecta(const LineaP4S2* pLinea, int64_t k) {
	char numero[12];
	snprintf(numero, sizeof(numero), "%010lld", k);
	return memcmp(pLinea->numero, numero, sizeof(pLinea->numero)) == 0
		&& pLinea->separador == ';' && pLinea->fin == '\n'
		&& memcmp(pLinea->texto, TEXTO_LINEA, sizeof(pLinea->texto)) == 0;
}

// Comprueba con LineaCorrecta todas las líneas completas del archivo ruta.
void PrimeraLineaIncorrecta(const char* ruta) {
	int64_t primera = -2;
	// Completar (Ejercicio 5.26)
	if (primera == -2)
		printf("No se puede mapear %s\n", ruta);
	else if (primera == -1)
		printf("Todas las líneas completas son correctas: %s\n", ruta);
	else if (primera >= 0)
		printf("La línea %lld es incorrecta: %s\n", primera, ruta);
	return;
}

// Invierte un bit del byte que está en posicion, como InvierteBit (sesión 1), pero
// sin SetFilePointerEx, ReadFile ni WriteFile: con el archivo mapeado.
// O eso pretende.
void InvierteBitMapa(const char* ruta, int64_t posicion, int bit) {
	ArchivoMapeado am;
	if (Mapea(ruta, false, &am)) {
		am.p[posicion] = (uint8_t)(am.p[posicion] ^ (1 << bit));	// Invierte el bit
		Desmapea(&am);
		printf("Invertido el bit %d del byte %lld de %s\n", bit, posicion, ruta);
	}
	else
		printf("No se puede mapear %s\n", ruta);
}


// Ejemplo de qsort: ordena una matriz de enteros de menor a mayor.
// qsort llama a la función de comparación con las direcciones de dos elementos.
// Debe devolver un valor negativo si el primero va antes, 0 si da igual y un
// valor positivo si el primero va después.
static int ComparaEnteros(const void* a, const void* b) {
	int x = *(const int*)a;		// a apunta a un elemento de la matriz: un int
	int y = *(const int*)b;
	return x < y ? -1 : (x > y ? 1 : 0);
}
static void EjemploQsort() {
	int v[] = { 5, 2, 9, 1, 7 };
	size_t n = sizeof(v) / sizeof(v[0]);		// Número de elementos de v
	// Matriz, número de elementos, tamaño de cada uno y función de comparación
	qsort(v, n, sizeof(v[0]), ComparaEnteros);
	for (size_t i = 0; i < n; i++)
		printf("%d ", v[i]);					// Imprime: 1 2 5 7 9
	printf("\n");
}

// Como ComparaEnteros, pero cada elemento es una línea: compara sus números.
static int ComparaLineas(const void* a, const void* b) {
	// Completar (Ejercicio 5.29)
	return 0;
}
// Para ordenar de mayor a menor basta con intercambiar a y b.
static int ComparaLineasInverso(const void* a, const void* b) {
	return ComparaLineas(b, a);
}
// Ordena por su número las líneas completas del archivo ruta: de menor a mayor o,
// si inverso es true, de mayor a menor. Los bytes del final que no forman una
// línea completa no se mueven.
void OrdenaMapa(const char* ruta, bool inverso) {
	ArchivoMapeado am = {};
	// Completar (Ejercicio 5.29): mapear el archivo.

	LineaP4S2* lineas = (LineaP4S2*)am.p;	// El archivo es una matriz de líneas
	size_t nLineas = (size_t)(am.tam / sizeof(LineaP4S2));
	dbg.CronoInicio();
	// Completar (Ejercicio 5.29): ordenar las nLineas líneas con qsort, como en
	//            EjemploQsort, con ComparaLineas o ComparaLineasInverso.

	printf("%zu líneas ordenadas en %.3f s, %s\n",
		nLineas, dbg.CronoLee(), inverso ? "de mayor a menor" : "de menor a mayor");
	Desmapea(&am);
}

//<-- hasta aquí, código inicial para la práctica 5, sesión 2
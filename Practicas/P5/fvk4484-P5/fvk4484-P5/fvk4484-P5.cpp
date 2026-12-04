#include <sslib/SSLib.h>
#include <locale.h>
using namespace ss;

#define DIR_DATOS    _DIR_DATOS_PRUEBA_P4S2_POR_DEFECTO   // Los datos de prueba son los de la práctica 4
#define FLUJO_SELLO  ":SS.sha256"   // Nombre del flujo donde se guarda la huella (el sello)
#define TAM_BUFFER   (64 * 1024)    // Tamaño del buffer de lectura

enum Resultado { CORRECTO, MODIFICADO, SIN_SELLO };
static const char* textoResultado[] = { "CORRECTO", "MODIFICADO", "SIN SELLO" };

// Cada una de estas funciones se usa o se completa en un ejercicio posterior
static bool CalculaHuella(const char* ruta, char cadHash[], int64_t* pTamArchivo);
static bool Sella(const char* ruta);
static Resultado Verifica(const char* ruta);
static bool InvierteBit(const char* ruta, int64_t posicion, int bit);
static void ListaFlujos(const char* ruta);

static Dbg dbg(true);

int mainSesion1(int argc, char* argv[])
{
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>
	dbg.CheckError(argc < 2 || argc > 4, 1, "Número de argumentos incorrecto.\n");

	if (_stricmp(argv[1], "/prueba") == 0) {
		dbg.CheckError(!dbg.P4S2_CreaDatosPrueba(), 2, "Error al crear datos de prueba.");
		printf("\nDatos de prueba creados en: % s\n", DIR_DATOS);
	}
	else if (argv[1][0] != '/') {	// Sin opción: solo calcula la huella de argv[1]
		char cadHash[Sha256::tamHASH256_HEX];
		int64_t tamArchivo;
		if (CalculaHuella(argv[1], cadHash, &tamArchivo))
			printf("%s  %s (%lld bytes)\n", cadHash, argv[1], tamArchivo);
	}
	else {							// El resto de las opciones necesitan una ruta en argv[2]
		dbg.CheckError(argc < 3, 3, "Falta la ruta.\n");
		if (_stricmp(argv[1], "/sellar") == 0)
			Sella(argv[2]);
		else if (_stricmp(argv[1], "/verificar") == 0)
			printf("%s: %s\n", textoResultado[Verifica(argv[2])], argv[2]);
		else if (_stricmp(argv[1], "/invertir") == 0)
			InvierteBit(argv[2], argc > 3 ? atoll(argv[3]) : 0, 0);
		else if (_stricmp(argv[1], "/flujos") == 0)
			ListaFlujos(argv[2]);
		else
			dbg.CheckError(true, 4, "Opción desconocida: %s\n", argv[1]);
	}
	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}

// Calcula la huella SHA-256 del archivo ruta. Es ProcesaRuta, de la práctica 4, ya terminada.
// Devuelve false si el archivo no se puede abrir o leer.
// Deja en cadHash la huella en hexadecimal y en *pTamArchivo el número de bytes leídos.
bool CalculaHuella(const char* ruta, char cadHash[], int64_t* pTamArchivo)
{
	Sha256 sha; // Objeto para calcular el hash256
	*pTamArchivo = 0;
	HANDLE hArchivo = CreateFileA(ruta, GENERIC_READ, FILE_SHARE_READ, NULL,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (dbg.CheckError(hArchivo == INVALID_HANDLE_VALUE, "No se puede abrir %s\n", ruta))
		return false;

	uint8_t* buffer = new uint8_t[TAM_BUFFER];  // Buffer de lectura, reservado dinámicamente (en heap)
	DWORD leidos = 0;
	BOOL ok;
	do {
		ok = ReadFile(hArchivo, buffer, TAM_BUFFER, &leidos, NULL);
		if (ok) {
			sha.Agregar(buffer, leidos);	// Solo los bytes leídos, no todo el buffer
			*pTamArchivo += leidos;
		}
	} while (ok && leidos == TAM_BUFFER);	// Fin de archivo: se lee menos de lo pedido
	dbg.CheckError(!ok, "Error al leer %s\n", ruta);
	CloseHandle(hArchivo);
	delete[] buffer;

	sha.Finalizar();
	sha.AHex(cadHash, Sha256::tamHASH256_HEX);
	return ok != FALSE;
}

// Guarda la huella del archivo ruta en un flujo del propio archivo: ruta:SS.sha256
bool Sella(const char* ruta)
{
	char cadHash[Sha256::tamHASH256_HEX];
	char nombreFlujo[SSLIB_MAX_RUTA];
	int64_t tamArchivo;
	if (!CalculaHuella(ruta, cadHash, &tamArchivo))
		return false;
	snprintf(nombreFlujo, sizeof(nombreFlujo), "%s%s", ruta, FLUJO_SELLO);

	// Completar: crear el flujo nombreFlujo, escribir en él los 64 caracteres de la huella,
	//            comprobar que se han escrito todos y cerrar.
	HANDLE hFlujo = CreateFileA(nombreFlujo, GENERIC_WRITE, 0, NULL,   //crear el flujo
		CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	if (hFlujo == INVALID_HANDLE_VALUE) {								//check que se ha abierto
		printf("No se puede crear el flujo %s\n", nombreFlujo);
		return false;
	}

	DWORD escritos = 0;													//64 caracteres
	BOOL ok = WriteFile(hFlujo, cadHash, 64, &escritos, NULL);
	CloseHandle(hFlujo);

	if (!ok || escritos != 64) {										//check que se ha escrito	
		printf("Error al escribir el sello de %s\n", ruta);
		return false;
	}

	printf("Sellado: %s\n   %s\n", ruta, cadHash);
	return true;
}

// Comprueba si el archivo ruta ha cambiado desde que se selló.
Resultado Verifica(const char* ruta)
{
	char nombreFlujo[SSLIB_MAX_RUTA];
	snprintf(nombreFlujo, sizeof(nombreFlujo), "%s%s", ruta, FLUJO_SELLO);

	// Abrir el flujo nombreFlujo para leer. Si no existe, devolver SIN_SELLO.
	HANDLE hFlujo = CreateFileA(nombreFlujo, GENERIC_READ, FILE_SHARE_READ, NULL,
	                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFlujo == INVALID_HANDLE_VALUE)
		return SIN_SELLO;

	// Leer el sello (64 caracteres) y cerrar.
	char sello[Sha256::tamHASH256_HEX];
	DWORD leidos = 0;
	BOOL ok = ReadFile(hFlujo, sello, 64, &leidos, NULL);
	CloseHandle(hFlujo);
	if (!ok || leidos != 64)
		return SIN_SELLO;

	// Calcular la huella actual, compararla con el sello
	// y devolver CORRECTO o MODIFICADO.
	char huella[Sha256::tamHASH256_HEX];
	int64_t tam;
	CalculaHuella(ruta, huella, &tam);
	return memcmp(sello, huella, 64) == 0 ? CORRECTO : MODIFICADO;
}




// Invierte un bit del byte que está en posicion, sin leer ni escribir el resto del archivo.
// O eso pretende.
bool InvierteBit(const char* ruta, int64_t posicion, int bit)
{
	HANDLE hArchivo = CreateFileA(ruta, GENERIC_READ | GENERIC_WRITE, 0, NULL,
		OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (dbg.CheckError(hArchivo == INVALID_HANDLE_VALUE, "No se puede abrir %s\n", ruta))
		return false;

	LARGE_INTEGER pos;
	pos.QuadPart = posicion;
	uint8_t dato = 0;
	DWORD n = 0;
	bool ok = SetFilePointerEx(hArchivo, pos, NULL, FILE_BEGIN)	// Coloca el puntero de archivo
		&& ReadFile(hArchivo, &dato, 1, &n, NULL) && n == 1;	// Lee un byte
	if (ok) {
		dato = (uint8_t)(dato ^ (1 << bit));					// Invierte el bit
		ok = WriteFile(hArchivo, &dato, 1, &n, NULL) && n == 1;	// Escribe el byte
	}
	dbg.CheckError(!ok, "No se puede modificar el byte %lld de %s\n", posicion, ruta);
	CloseHandle(hArchivo);
	return ok;
}




// Imprime el tamaño y el nombre de todos los flujos de un archivo.
// FindFirstStreamW y FindNextStreamW solo existen en versión Unicode (W): no hay versión A.
void ListaFlujos(const char* ruta)
{
	wchar_t rutaW[SSLIB_MAX_RUTA];		// La ruta, en Unicode
	char nombre[SSLIB_MAX_RUTA];		// El nombre de cada flujo, en ANSI
	WIN32_FIND_STREAM_DATA datos;

	MultiByteToWideChar(CP_ACP, 0, ruta, -1, rutaW, SSLIB_MAX_RUTA);
	HANDLE hBusca = FindFirstStreamW(rutaW, FindStreamInfoStandard, &datos, 0);
	if (dbg.CheckError(hBusca == INVALID_HANDLE_VALUE, "No se pueden listar los flujos de %s\n", ruta))
		return;
	do {
		WideCharToMultiByte(CP_ACP, 0, datos.cStreamName, -1, nombre, SSLIB_MAX_RUTA, NULL, NULL);
		printf("%12lld  %s%s\n", datos.StreamSize.QuadPart, ruta, nombre);
	} while (FindNextStreamW(hBusca, &datos));
	FindClose(hBusca);
}
//<-- hasta aquí, código inicial para la práctica 5, sesión 1
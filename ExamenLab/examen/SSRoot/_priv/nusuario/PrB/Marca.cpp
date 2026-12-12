// Marca.cpp: ejercicio B del examen de prácticas de Software de Sistemas (11/12/2026).
// La marca de la web: el flujo Zone.Identifier de los archivos descargados.
//
// Cada vez que se ejecuta, con cualquier opción o sin ninguna, el programa crea de nuevo la carpeta
// de pruebas, C:\tmp\ExB\descargas, con sus archivos y sus marcas. Opciones:
//   (sin opción)            Solo crea la carpeta de pruebas.
//   /marca ruta             Muestra la marca completa de un archivo.
//   /informe                Muestra si cada archivo de la carpeta de pruebas es de zona internet.
//   /desbloquea [carpeta]   Quita la marca a los archivos de las zonas 3 y 4 de la carpeta
//                           (por defecto, la de pruebas) y de sus subcarpetas.
//   /comprueba              Comprueba si los apartados b, c y d son correctos.
//
// Complete LeeMarca (apartado b), ZonaInternet (apartado c) y Desbloquea (apartado d).
// No modifique el resto del código.
#include <sslib/SSLib.h>
#include <sslib/exInit/exInit_261211_7.hpp>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

using namespace ss;

#define FLUJO_MARCA ":Zone.Identifier"	// Flujo de la marca: informe.html:Zone.Identifier

const size_t TAM_MARCA = 1024;		// Tamaño del buffer de la marca, con el '\0': cabe cualquier marca de prueba

static Dbg dbg(true);	// Salida por pantalla y por depuración

static char* LeeMarca(const char* ruta, char* buffer, size_t tamBuffer);
static bool ZonaInternet(const char* marca);
static int Desbloquea(const char* carpeta);
static void MuestraMarca(const char* ruta);
static void Informe(const exInit_261211_7& ex);
static bool Comprueba(exInit_261211_7& ex);
static int Uso(const char* programa, const char* carpeta);

int main(int argc, char* argv[])
{
	setlocale(LC_ALL, "Spanish");
	exInit_261211_7 ex;
	// La carpeta de pruebas se crea de nuevo cada vez que se ejecuta el programa
	if (dbg.CheckError(!ex.CreaDescargas(), "No se han podido crear los datos de prueba.\n"))
		return 3;
	if (argc < 2) {		// Sin argumentos: solo crea la carpeta de pruebas
		printf("Creada la carpeta de pruebas %s (%d archivos).\n", ex.Carpeta(), ex.NumArchivos());
		return 0;
	}
	const char* opcion = argv[1];
	if (_stricmp(opcion, "/marca") == 0 && argc == 3)
		MuestraMarca(argv[2]);
	else if (_stricmp(opcion, "/informe") == 0 && argc == 2)
		Informe(ex);
	else if (_stricmp(opcion, "/desbloquea") == 0 && argc <= 3) {
		const char* carpeta = (argc == 3) ? argv[2] : ex.Carpeta();
		int desbloqueados = Desbloquea(carpeta);
		if (desbloqueados >= 0)
			printf("%d archivos desbloqueados en %s.\n", desbloqueados, carpeta);
	}
	else if (_stricmp(opcion, "/comprueba") == 0 && argc == 2)
		return Comprueba(ex) ? 0 : 3;
	else
		return Uso(argv[0], ex.Carpeta());
	return 0;
}

// Apartados b, c y d: completar.

// b) Deja en buffer el contenido del flujo Zone.Identifier del archivo ruta, terminado en '\0',
//    y devuelve buffer. Si la marca no cabe en los tamBuffer caracteres de buffer, deja sus
//    tamBuffer - 1 primeros caracteres y el '\0'.
//    Si el archivo no tiene marca (CreateFileA falla con el error ERROR_FILE_NOT_FOUND),
//    devuelve nullptr sin dar ningún mensaje. Si falla cualquier otra cosa, da un mensaje
//    con CheckError y devuelve nullptr.
//    Use CreateFileA y ReadFile.
static char* LeeMarca(const char* ruta, char* buffer, size_t tamBuffer)
{
	// Completar
	return nullptr;
}

// c) Devuelve true si la marca contiene ZoneId=3 o ZoneId=4, false en caso contrario.
static bool ZonaInternet(const char* marca)
{
	// Completar
	return false;
}

// d) Quita la marca a todos los archivos de carpeta y de sus subcarpetas que son de la zona
//    3 o 4, sin cambiar nada más. Devuelve el número de archivos a los que ha quitado la marca,
//    o -1 si no se puede obtener la lista de archivos.
//    La lista de archivos y el bucle ya están hechos: complete lo que falte en la función.
static int Desbloquea(const char* carpeta)
{
	FileSys fs;
	int nArchivos = 0;
	char** archivos = fs.ArchivosEnDirectorio(&nArchivos, carpeta);	// la lista la libera fs
	if (dbg.CheckError(archivos == nullptr, "No se pueden obtener los archivos de %s\n", carpeta))
		return -1;
	int desbloqueados = 0;
	for (int i = 0; i < nArchivos; i++) {
		// Completar: archivos[i] es la ruta completa de cada archivo
	}
	return desbloqueados;
}

// Código dado. No hay que modificarlo.

// Opción /marca: la marca completa de un archivo (apartado b)
static void MuestraMarca(const char* ruta)
{
	if (dbg.CheckError(GetFileAttributesA(ruta) == INVALID_FILE_ATTRIBUTES, "No se encuentra %s\n", ruta))
		return;
	char marca[TAM_MARCA];
	if (LeeMarca(ruta, marca, sizeof(marca)) == nullptr) {
		printf("%s no tiene marca.\n", ruta);
		return;
	}
	printf("Marca de %s:\n%s", ruta, marca);
	size_t lon = strlen(marca);
	if (lon > 0 && marca[lon - 1] != '\n')
		printf("\n");
}

// Opción /informe: si cada archivo de la carpeta de pruebas es de zona internet (apartados b y c)
static void Informe(const exInit_261211_7& ex)
{
	printf("%-14s  %s\n", "Archivo", "Zona internet");
	size_t lonCarpeta = strlen(ex.Carpeta());
	for (int i = 0; i < ex.NumArchivos(); i++) {
		const char* ruta = ex.Archivo(i);
		const char* nombre = ruta + lonCarpeta + 1;		// sin la carpeta de pruebas
		char marca[TAM_MARCA];
		if (LeeMarca(ruta, marca, sizeof(marca)) == nullptr)
			printf("%-14s  sin marca\n", nombre);
		else
			printf("%-14s  %s\n", nombre, ZonaInternet(marca) ? "sí" : "no");
	}
}

// Opción /comprueba: comprueba los apartados b, c y d con la carpeta de pruebas recién creada
static bool Comprueba(exInit_261211_7& ex)
{
	printf("Creada la carpeta de pruebas %s (%d archivos).\n", ex.Carpeta(), ex.NumArchivos());

	// Apartado b: la marca de cada archivo de la carpeta de pruebas, leída en un buffer en el
	// que cabe y en uno de TAM_PEQUE caracteres, en el que no cabe. Los dos tienen 4 caracteres
	// más de los que se pasan a LeeMarca, para comprobar que no escribe fuera.
	const size_t TAM_PEQUE = 16;
	size_t lonCarpeta = strlen(ex.Carpeta());
	int correctos = 0;
	for (int i = 0; i < ex.NumArchivos(); i++) {
		const char* nombre = ex.Archivo(i) + lonCarpeta + 1;
		char marca[TAM_MARCA + 4];
		memset(marca, '#', sizeof(marca));
		char* leida = LeeMarca(ex.Archivo(i), marca, TAM_MARCA);
		bool bien = ex.CompruebaMarca(i, leida);
		if (leida != nullptr && leida != marca) {
			printf("b) %s: LeeMarca no devuelve buffer.\n", nombre);
			bien = false;
		}
		if (memcmp(marca + TAM_MARCA, "####", 4) != 0) {
			printf("b) %s: LeeMarca escribe fuera de buffer, después de sus %zu caracteres.\n", nombre, TAM_MARCA);
			bien = false;
		}
		if (bien && leida != nullptr) {
			char peque[TAM_PEQUE + 4];
			memset(peque, '#', sizeof(peque));
			size_t lon = strlen(marca);
			size_t esperada = (lon < TAM_PEQUE - 1) ? lon : TAM_PEQUE - 1;
			if (LeeMarca(ex.Archivo(i), peque, TAM_PEQUE) != peque
				|| memcmp(peque, marca, esperada) != 0 || peque[esperada] != '\0') {
				printf("b) %s: con un buffer de %zu caracteres, LeeMarca debe dejar los %zu primeros y el '\\0'.\n",
					nombre, TAM_PEQUE, esperada);
				bien = false;
			}
			if (memcmp(peque + TAM_PEQUE, "####", 4) != 0) {
				printf("b) %s: con un buffer de %zu caracteres, LeeMarca escribe fuera de él.\n", nombre, TAM_PEQUE);
				bien = false;
			}
		}
		if (bien)
			correctos++;
	}
	printf("   b) LeeMarca: %d de %d archivos correctos.\n", correctos, ex.NumArchivos());
	bool ok = (correctos == ex.NumArchivos());

	// Apartado c: marcas de prueba
	correctos = 0;
	for (int j = 0; j < ex.NumCasosZona(); j++)
		if (ex.CompruebaZonaInternet(j, ZonaInternet(ex.CasoZona(j))))
			correctos++;
	printf("   c) ZonaInternet: %d de %d casos correctos.\n", correctos, ex.NumCasosZona());
	ok = ok && (correctos == ex.NumCasosZona());

	// Apartado d: desbloquea la carpeta de pruebas. Una segunda llamada no debe desbloquear ninguno.
	int desbloqueados = Desbloquea(ex.Carpeta());
	bool bien = ex.CompruebaDesbloqueo(desbloqueados);
	if (bien) {
		desbloqueados = Desbloquea(ex.Carpeta());
		if (desbloqueados != 0) {
			printf("d) La segunda llamada a Desbloquea devuelve %d, y debe devolver 0.\n", desbloqueados);
			bien = false;
		}
	}
	printf("   d) Desbloquea: %s.\n", bien ? "CORRECTO" : "INCORRECTO");
	return ok && bien;
}

static int Uso(const char* programa, const char* carpeta)
{
	printf("Uso: %s [opción]\n"
		"  (sin opción)            Solo crea la carpeta de pruebas.\n"
		"  /marca ruta             Muestra la marca completa de un archivo.\n"
		"  /informe                Si cada archivo de la carpeta de pruebas es de zona internet.\n"
		"  /desbloquea [carpeta]   Quita la marca a los archivos de las zonas 3 y 4.\n"
		"  /comprueba              Comprueba si los apartados b, c y d son correctos.\n"
		"La carpeta de pruebas, %s, se crea de nuevo cada vez que se ejecuta el programa.\n",
		programa, carpeta);
	return 1;
}

// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include<Windows.h>
#include "sslib/SSLib.h"
#include <shlwapi.h>

static void MuestraNroArchivosEncontradosEnDirectorio(int encontrados, const char* pDir);
static void ImprimeArchivosEnDirectorio(char* listaArchivos[]);
static void ImprimeArchivosYTamanioEnDirectorio(char* listaArchivos[], const char* pDir);
size_t CalculaBytesEnArchivos(char* plista[], int nroArchivos);

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>

	//->aquí va el código inicial de la práctica
	// Copiar esto dentro de la función main, tras setlocale...

	// Clases declaradas en SSLib. Hay que incluir sslib/SSLib.h
	ss::Dbg dbg(true);
	ss::FileSys fs;
	// Para depurar este programa, poner . en Propiedades del proyecto->Depurar->Directorio de trabajo
	const char* pDir = argv[1];		//Nombre del directorio a procesar
	// comprueba si el directorio existe
	dbg.CheckError(argc < 2, 1, "Debe indicar el nombre del directorio a procesar");
	DWORD atributos = GetFileAttributesA(argv[1]);
	dbg.CheckError(atributos == INVALID_FILE_ATTRIBUTES, 2, "No se ha dado un nombre de directorio correcto: %s", argv[1]);
	dbg.CheckError((atributos & FILE_ATTRIBUTE_DIRECTORY) == 0, 3, "No es un directorio: %s", argv[1]);

	// Obtiene la lista de archivos en el directorio
	int encontrados;
	char** plistaArchivos;  // Este tipo se puede usar como dirección de una matriz de punteros a char. 
	// Es similar a char* envp[], pero esa nomenclatura NO se puede usar en una definición de variable.

	plistaArchivos = fs.ArchivosEnDirectorio(&encontrados, pDir);
	dbg.CheckError(plistaArchivos == nullptr, 4, "No se han encontrado archivos en la carpeta %s\n", pDir);

	MuestraNroArchivosEncontradosEnDirectorio(encontrados, pDir);
	//ImprimeArchivosEnDirectorio(plistaArchivos);
	ImprimeArchivosYTamanioEnDirectorio(plistaArchivos, pDir);
	size_t tamanoTotal = CalculaBytesEnArchivos(plistaArchivos, encontrados);
	printf("El tamano total de los archivos es: %zu bytes\n", tamanoTotal);

	//printf("Se han encontrado %d archivos en la carpeta %s\n", encontrados, pDir);

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}

static void MuestraNroArchivosEncontradosEnDirectorio(int encontrados, const char* pDir) {
	
	char rutaCompleta[1024];

	DWORD longitud = GetFullPathNameA(
		pDir,
		sizeof(rutaCompleta),
		rutaCompleta,
		nullptr
	);

	if (longitud == 0 || longitud >= sizeof(rutaCompleta)) {
		printf("Error, ningun fichero encontrado.\n");
		return;
	}

	printf("Se han encontrado %d archivos en %s.\n", 
		encontrados, pDir);
}

static void ImprimeArchivosEnDirectorio(char* listaArchivos[]) {
	int i = 0;
	// Imprime la lista de archivos mientras no se encuentre un puntero nulo
	while (listaArchivos[i] != nullptr)
	{
		printf("#%d: %s\n", i, listaArchivos[i]);
		i++;
	}
}

size_t CalculaBytesEnArchivos(char* plista[], int nroArchivos);

static void ImprimeArchivosYTamanioEnDirectorio(char* listaArchivos[], const char* pDir) {
	int i = 0;
	// Imprime la lista de archivos mientras no se encuentre un puntero nulo
	WIN32_FILE_ATTRIBUTE_DATA infoArchivo;
	char textoTamano[64];
	while (listaArchivos[i] != nullptr)
	{
		if (GetFileAttributesExA(pDir, GetFileExInfoStandard, &infoArchivo))
		{
			ULONGLONG tamano = ((ULONGLONG)infoArchivo.nFileSizeHigh << 32) | infoArchivo.nFileSizeLow;
			StrFormatByteSize64A(tamano, textoTamano, sizeof(textoTamano));
			printf("#%d: %s (%s)\n", i, listaArchivos[i], textoTamano);
		}
		else
		{
			printf("#%d: %s (Error al obtener tamano: %s)\n", i, listaArchivos[i]);
		}
		i++;
	}
}

size_t CalculaBytesEnArchivos(char* plista[], int nroArchivos) {
	size_t totalBytes = 0;
	WIN32_FILE_ATTRIBUTE_DATA infoArchivo;

	for (int i = 0; i < nroArchivos; i++)
	{
		if (plista[i] == nullptr) {
			break;
		}
		if (GetFileAttributesExA(plista[i], GetFileExInfoStandard, &infoArchivo))
		{
			ULONGLONG tamano = ((ULONGLONG)infoArchivo.nFileSizeHigh << 32) | infoArchivo.nFileSizeLow;
			totalBytes += (size_t)tamano;
		}
		else
		{
			printf("Error leyendo %s. Codigo: %lu\n", plista[i], GetLastError());
		}
	}
	return totalBytes;
}
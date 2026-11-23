// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <Windows.h>
#include <sslib/SSLib.h>
bool MuestraNroArchivosEncontradosEnDirectorio(int nroArchivos, const char* pdir);
static void ImprimeArchivosEnDirectorio(char* listaArchivos[]);

using namespace ss;
//Configuración en Depuración->Entorno
//PATH=$(AAComm)bin\sslib\$(PlatformTarget);%PATH%

int mainSesion1(int argc, char* argv[], char* envp[])
{
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>

	// Copiar esto dentro de la función main, tras setlocale...

	// Clases declaradas en SSLib. Hay que incluir sslib/SSLib.h
	Dbg dbg(true);
	FileSys fs;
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

	//printf("Se han encontrado %d archivos en la carpeta %s\n", encontrados, pDir);
	MuestraNroArchivosEncontradosEnDirectorio(encontrados, pDir);
	ImprimeArchivosEnDirectorio(plistaArchivos);
	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}

bool MuestraNroArchivosEncontradosEnDirectorio(int nroArchivos, const char* pdir) {
	bool res = false;
	CHAR buffer[MAX_PATH];
	DWORD tamDevuelto = GetFullPathNameA(pdir, MAX_PATH, buffer, NULL);
	CheckError(tamDevuelto == 0, 1, "No se pudo ejecutar GetFullPathNameA");
	printf("Se han encontrado %d archivos en la carpeta %s\n", nroArchivos, buffer);
	return res;
}

static void ImprimeArchivosEnDirectorio(char* listaArchivos[]) {
	int i = 0;
	Dbg dbg(true);
	// Imprime la lista de archivos mientras no se encuentre un puntero nulo
	while (listaArchivos[i] != nullptr)
	{
		uint64_t tam = 0;
		WIN32_FILE_ATTRIBUTE_DATA info;
		BOOL res = GetFileAttributesExA(listaArchivos[i], GetFileExInfoStandard, &info);
		dbg.CheckError(res == false, 2, "Error en GetFileAttributesExA");
		tam = ((uint64_t)info.nFileSizeHigh << 32) + info.nFileSizeLow;


		printf("#%d: %s (%lld)\n", i, listaArchivos[i], tam);
		i++;
	}
}
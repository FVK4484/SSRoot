/*
 * ExploraHex.cpp
 * Inspector hexadecimal: enseña el contenido de un fichero en hexadecimal y
 * como texto, agrupando los bytes en celdas.
 *
 *     PrA fichero bytesCelda bytesFila [test]
 */
#include "ExploraHex.h"

/* true si el cuarto argumento es "test", con mayúsculas o minúsculas */
static bool EsModoPrueba(int argc, char* argv[])
{
	if (argc < 5)
		return false;
	// CompareStringA puede ignorar mayúsculas. -1: las cadenas terminan en '\0'
	return CompareStringA(LOCALE_USER_DEFAULT, LINGUISTIC_IGNORECASE, argv[4], -1, "test", -1) == CSTR_EQUAL;
}

/* Deja en destino la ruta del fichero dentro de la carpeta de pruebas */
static void RutaDePrueba(ss::Dbg& traza, const char* fichero, char* destino, size_t tamDestino)
{
	char raiz[MAX_PATH];
	DWORD lon = GetEnvironmentVariableA("AAComm", raiz, sizeof(raiz));
	traza.CheckError(lon == 0 || lon >= sizeof(raiz), kSinVariableAAComm,
		"La variable de entorno AAComm no existe o no cabe en el buffer.\n");
	snprintf(destino, tamDestino, "%s%s%s", raiz, DIR_PRUEBAS, fichero);
}

/* Escribe el informe de lo mostrado y, para comprobarlo, enseña también el informe desde la memoria */
static void MuestraInforme(InspectorHex& insp)
{
	Informe_t inf;	// sin inicializar a propósito: así se ve el relleno (padding) entre campos
	insp.ObtenInforme(&inf);
	printf("\nTotal: %u bytes en %u filas (celdas de %d bytes, %d bytes por fila).\n",
		inf.total, inf.filas, inf.tamCelda, inf.anchoFila);

	printf("\n\nComprobación: el informe, visto desde la memoria.\n"
		"Informe_t ocupa %zu bytes (uint16-char-uint32-uint8-uint32):\n", sizeof(Informe_t));
	insp.MuestraBloque(&inf, sizeof(inf));
}

int main(int argc, char* argv[])
{
	setlocale(LC_ALL, "Spanish");
	ss::Dbg traza(true);	// errores por consola y por la ventana Salida

	traza.CheckError(argc < 4, kPocosArgumentos, "No hay argumentos suficientes.\n" AYUDA);
	traza.CheckError(argc > 5, kDemasiadosArgumentos, "Hay demasiados argumentos.\n" AYUDA);

	int tamCelda = atoi(argv[2]);
	traza.CheckError(!InspectorHex::CeldaValida(tamCelda), kCeldaIncorrecta,
		"%d no es un tamaño de celda válido: tiene que ser 1, 2, 4 u 8.\n", tamCelda);
	int anchoFila = atoi(argv[3]);
	traza.CheckError(!InspectorHex::AnchoValido(anchoFila), kFilaIncorrecta,
		"%d no es un número de bytes por fila válido: tiene que ser 8, 16 o 32.\n", anchoFila);

	// Con "test", el fichero se busca en la carpeta de pruebas
	const char* fichero = argv[1];
	char rutaPrueba[MAX_PATH];
	if (EsModoPrueba(argc, argv)) {
		RutaDePrueba(traza, fichero, rutaPrueba, sizeof(rutaPrueba));
		fichero = rutaPrueba;
	}

	// El fichero tiene que existir. Su ruta absoluta aparece en la cabecera
	traza.CheckError(GetFileAttributesA(fichero) == INVALID_FILE_ATTRIBUTES, kFalloFichero,
		"El fichero no existe:\n   %s\n", fichero);
	char rutaAbsoluta[MAX_PATH];
	traza.CheckError(GetFullPathNameA(fichero, sizeof(rutaAbsoluta), rutaAbsoluta, NULL) == 0, kFalloFichero,
		"No se puede obtener la ruta absoluta de:\n   %s\n", fichero);

	InspectorHex insp(anchoFila, tamCelda);
	int total = -1;
	bool correcto = insp.MuestraFichero(rutaAbsoluta, &total);
	traza.CheckError(!correcto || total < 0, kFalloFichero, "No se ha podido mostrar el fichero.\n");

	MuestraInforme(insp);

	printf("\nPulse ENTRAR para salir...\n");
	(void)getchar();
	return kSalidaOk;
}

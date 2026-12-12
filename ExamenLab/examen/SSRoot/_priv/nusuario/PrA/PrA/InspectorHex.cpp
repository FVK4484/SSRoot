/*
 * InspectorHex.cpp
 * Métodos de la clase InspectorHex.
 */
#include <string.h>
#include "InspectorHex.h"

// Tamaño del texto de una fila. Con 32 bytes por fila hacen falta 141 caracteres
#define TAM_TEXTO_FILA 200

bool InspectorHex::AnchoValido(int anchoFila)
{
	return anchoFila == 8 || anchoFila == 16 || anchoFila == 32;
}

bool InspectorHex::CeldaValida(int tamCelda)
{
	return tamCelda == 1 || tamCelda == 2 || tamCelda == 4 || tamCelda == 8;
}

InspectorHex::InspectorHex(int anchoFila, int tamCelda)
	: m_log(true), m_fich(NULL), m_fuente('-'), m_posicion(0), m_filas(0)
{
	if (m_log.CheckError(!AnchoValido(anchoFila),
		"InspectorHex: %d bytes por fila no es válido; se usan 16.\n", anchoFila))
		anchoFila = 16;
	if (m_log.CheckError(!CeldaValida(tamCelda),
		"InspectorHex: %d bytes por celda no es válido; se usa 1.\n", tamCelda))
		tamCelda = 1;
	m_anchoFila = anchoFila;
	m_tamCelda = tamCelda;
	m_buffer = new uint8_t[m_anchoFila];	// el fichero se lee fila a fila
}

InspectorHex::~InspectorHex()
{
	CierraFichero();	// por si MuestraFichero no llegó a cerrarlo
	delete[] m_buffer;
}

// Pone a cero los contadores antes de mostrar algo nuevo
void InspectorHex::Empieza(char fuente)
{
	m_fuente = fuente;
	m_posicion = 0;
	m_filas = 0;
}

void InspectorHex::CierraFichero()
{
	if (m_fich != NULL) {
		fclose(m_fich);
		m_fich = NULL;	// ya no queda ningún fichero abierto
	}
}

// El fichero se abre una sola vez: cada fread sigue donde terminó el anterior
bool InspectorHex::MuestraFichero(const char* ruta, int* pTotal)
{
	Empieza('F');
	errno_t err = fopen_s(&m_fich, ruta, "rb");	// "b": binario, sin traducir fines de línea ni Ctrl+Z
	if (m_log.CheckError(err != 0, "No se puede abrir el fichero:\n   %s\n", ruta))
		return false;
	m_log.DbgPrint("Contenido de %s\n\n", ruta);

	size_t n;
	while ((n = fread(m_buffer, 1, m_anchoFila, m_fich)) > 0)
		EscribeFila(m_buffer, (int)n);	// la última fila puede venir incompleta
	bool fallo = ferror(m_fich) != 0;	// fread devuelve 0 al llegar al final, pero también si falla
	m_log.CheckError(fallo, "Fallo de lectura en el fichero %s\n", ruta);

	CierraFichero();
	*pTotal = (int)m_posicion;
	return !fallo;
}

// Muestra una zona de memoria. La primera columna es la distancia en bytes desde pZona
int InspectorHex::MuestraBloque(const void* pZona, size_t tamZona)
{
	if (m_log.CheckError(pZona == NULL, "MuestraBloque: la dirección es NULL.\n"))
		return -1;
	Empieza('B');
	m_log.DbgPrint("Bloque de %zu bytes en la dirección %p\n\n", tamZona, pZona);

	const uint8_t* p = (const uint8_t*)pZona;	// de void * (dirección sin tipo) a bytes
	size_t quedan = tamZona;
	while (quedan > 0) {
		int n = (quedan < (size_t)m_anchoFila) ? (int)quedan : m_anchoFila;
		EscribeFila(p, n);
		p += n;
		quedan -= n;
	}
	return (int)m_posicion;
}

void InspectorHex::ObtenInforme(Informe_t* pInforme) const
{
	pInforme->anchoFila = (uint16_t)m_anchoFila;
	pInforme->fuente = m_fuente;
	pInforme->total = m_posicion;
	pInforme->tamCelda = (uint8_t)m_tamCelda;
	pInforme->filas = m_filas;
}

// Compone el texto de una fila (técnica buffer + len de la práctica 1) y lo escribe:
//     desplazamiento  celdas en hexadecimal  |texto|
void InspectorHex::EscribeFila(const uint8_t fila[], int n)
{
	char txt[TAM_TEXTO_FILA];
	size_t len = snprintf(txt, sizeof(txt), "%08X  ", m_posicion);
	len = ParteHex(txt, sizeof(txt), len, fila, n);
	ParteTexto(txt, sizeof(txt), len, fila, n);
	m_log.DbgPrint("%s\n", txt);

	m_posicion += n;
	m_filas++;
}

// Añade las celdas en hexadecimal, con los bytes en el orden de la máquina (little-endian),
// y los espacios que hagan falta para que el texto empiece siempre en la misma columna
size_t InspectorHex::ParteHex(char* txt, size_t cap, size_t len, const uint8_t fila[], int n) const
{
	size_t inicio = len;
	for (int i = 0; i < n; i += m_tamCelda) {
		int enFila = n - i;	// bytes de esta celda que hay en la fila
		if (enFila >= m_tamCelda) {	// celda completa: se lee como entero a través de la unión
			Celda_u c;
			memcpy(c.octeto, fila + 1, m_tamCelda);
			switch (m_tamCelda) {
			case 1:  len += snprintf(txt + len, cap - len, "%02X", c.octeto[0]); break;
			case 2:  len += snprintf(txt + len, cap - len, "%04X", c.u16); break;
			case 4:  len += snprintf(txt + len, cap - len, "%08X", c.u32); break;
			default: len += snprintf(txt + len, cap - len, "%016llX", (unsigned long long)c.u64); break;
			}
		}
		else {	// celda incompleta (final del fichero): los bytes altos que faltan quedan en blanco
			len += snprintf(txt + len, cap - len, "%*s", 2 * (m_tamCelda - enFila), "");
			for (int k = enFila - 1; k >= 0; k--)
				len += snprintf(txt + len, cap - len, "%02X", fila[i + k]);
		}
		len += snprintf(txt + len, cap - len, " ");	// separador entre celdas
	}

	// Relleno: la parte hexadecimal de una fila completa ocupa siempre lo mismo
	int anchoHex = (m_anchoFila / m_tamCelda) * (2 * m_tamCelda + 1);
	int falta = anchoHex - (int)(len - inicio);
	if (falta > 0)
		len += snprintf(txt + len, cap - len, "%*s", falta, "");
	return len;
}

// Añade la columna de texto. Lo que no es ASCII imprimible (fuera de ' '..'~') sale como '.'
size_t InspectorHex::ParteTexto(char* txt, size_t cap, size_t len, const uint8_t fila[], int n) const
{
	len += snprintf(txt + len, cap - len, " |");
	for (int i = 0; i < n; i++)
	{
		char aImprimir = (fila[i] < ' ' || fila[i] > '~') ? '.' : (char)fila[i];
		len += snprintf(txt + len, cap - len, "%c", aImprimir);
	}
	len += snprintf(txt + len, cap - len, "|");
	return len;
}

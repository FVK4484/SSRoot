/*
 * InspectorHex.h
 * Clase InspectorHex: enseña en hexadecimal y como texto el contenido de un
 * fichero o de una zona de memoria.
 */
#ifndef INSPECTORHEX_H
#define INSPECTORHEX_H

#include <stdio.h>
#include <sslib/SSLib.h>
#include "TiposHex.h"

class InspectorHex
{
public:
	// Valores admitidos: 8, 16 o 32 bytes por fila; 1, 2, 4 u 8 bytes por celda
	static bool AnchoValido(int anchoFila);
	static bool CeldaValida(int tamCelda);

	InspectorHex(int anchoFila = 16, int tamCelda = 1);
	~InspectorHex();

	// Muestra el fichero entero. Devuelve false si falla; los bytes mostrados quedan en *pTotal
	bool MuestraFichero(const char* ruta, int* pTotal);
	// Muestra tamZona bytes a partir de pZona. Devuelve los bytes mostrados, o -1 si falla
	int MuestraBloque(const void* pZona, size_t tamZona);
	// Copia en *pInforme los datos de lo último que se ha mostrado
	void ObtenInforme(Informe_t* pInforme) const;

	// Sin copias: dos objetos compartirían m_buffer y m_fich, y se liberarían dos veces (N3)
	InspectorHex(const InspectorHex&) = delete;
	InspectorHex& operator=(const InspectorHex&) = delete;

private:
	ss::Dbg  m_log;		// mensajes y errores, por consola y por la ventana Salida
	FILE*    m_fich;		// fichero abierto, o NULL si no hay ninguno
	char     m_fuente;	// 'F' o 'B': qué se ha mostrado por última vez
	uint32_t m_posicion;	// desplazamiento del siguiente byte que se va a mostrar
	uint32_t m_filas;	// filas mostradas
	int      m_anchoFila;	// bytes por fila
	int      m_tamCelda;	// bytes por celda
	uint8_t* m_buffer;	// una fila leída del fichero (memoria dinámica)

	void   Empieza(char fuente);
	void   CierraFichero();
	void   EscribeFila(const uint8_t fila[], int n);
	size_t ParteHex(char* txt, size_t cap, size_t len, const uint8_t fila[], int n) const;
	size_t ParteTexto(char* txt, size_t cap, size_t len, const uint8_t fila[], int n) const;
};

#endif
